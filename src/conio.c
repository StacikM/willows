#include "kernel.h"
/* Windows console API for games and tools: input events (ReadConsoleInput & co), cursor position and visibility, colours, screen info.
   Output control is expressed as ANSI escape sequences written to the program's stdout, which both the Terminal app and the kernel Console window interpret. */
typedef u32 DWORD; typedef i32 BOOL; typedef u64 HANDLE;
static void emit(const char *s){ for(;*s;s++) kputc(*s); }
static void emit_num(int v){ char b[12]; int i=11; b[i]=0; if(v<0) v=0; do{ b[--i]=(char)('0'+v%10); v/=10; }while(v); emit(b+i); }

/* INPUT_RECORD (20 bytes): EventType u16 (KEY_EVENT = 1), then KEY_EVENT_RECORD { bKeyDown u32, wRepeatCount u16, wVirtualKeyCode u16, wVirtualScanCode u16, char u16, dwControlKeyState u32 } */
static void fill_rec(u8 *r, int vk, int ch, int down, int st, int wide){
  memset(r,0,20); *(u16*)r=1; *(u32*)(r+4)=down? 1 : 0; *(u16*)(r+8)=1; *(u16*)(r+10)=(u16)vk;
  static const u8 scan[256]={[0x08]=0x0E,[0x09]=0x0F,[0x0D]=0x1C,[0x1B]=0x01,[0x20]=0x39,[0x25]=0x4B,[0x26]=0x48,[0x27]=0x4D,[0x28]=0x50,[0x21]=0x49,[0x22]=0x51,[0x24]=0x47,[0x23]=0x4F,[0x2E]=0x53};
  *(u16*)(r+12)=scan[vk&255]; *(u16*)(r+14)=(u16)(wide? ch : (ch&255)); *(u32*)(r+16)=(u32)st;
}
/* Only the input handle has input events: on an output handle (stdout 7, stderr 11 in win32.c) this fails, as on Windows. Python
   tells console input from output this way, and took stdout for input ("Cannot open console input buffer for writing"). */
static int WINAPI c_GetNumberOfConsoleInputEvents(HANDLE h, DWORD *n){ if(h==7 || h==11 || h==H_CONOUT){ win32_set_last_error(6); return 0; } con_reads(); if(n) *n=(DWORD)ci_count(); return 1; }
static int read_events(u8 *rec, DWORD len, DWORD *got, int remove, int wide, int block){
  con_reads(); if(got) *got=0; if(!len) return 1;
  if(block) while(ci_count()==0) idle_wait();
  DWORD k=0; int vk,ch,down,st;
  while(k<len && ci_pop(&vk,&ch,&down,&st,remove)){ fill_rec(rec+k*20,vk,ch,down,st,wide); k++; if(!remove) break; }   /* peek returns the first event only */
  if(got) *got=k; return 1;
}
static int WINAPI c_ReadConsoleInputA(HANDLE h, u8 *rec, DWORD len, DWORD *got){ (void)h; return read_events(rec,len,got,1,0,1); }
static int WINAPI c_ReadConsoleInputW(HANDLE h, u8 *rec, DWORD len, DWORD *got){ (void)h; return read_events(rec,len,got,1,1,1); }
static int WINAPI c_PeekConsoleInputA(HANDLE h, u8 *rec, DWORD len, DWORD *got){ (void)h; return read_events(rec,len,got,0,0,0); }
static int WINAPI c_PeekConsoleInputW(HANDLE h, u8 *rec, DWORD len, DWORD *got){ (void)h; return read_events(rec,len,got,0,1,0); }
static int WINAPI c_FlushConsoleInputBuffer(HANDLE h){ (void)h; con_reads(); ci_flush(); kb_flush(); return 1; }

/* output control */
static int WINAPI c_SetConsoleCursorPosition(HANDLE h, u32 coord){ (void)h; emit("\x1b["); emit_num((int)(coord>>16)+1); kputc(';'); emit_num((int)(coord&0xFFFF)+1); kputc('H'); return 1; }
static int WINAPI c_SetConsoleCursorInfo(HANDLE h, const u32 *ci){ (void)h; emit(ci && ci[1]==0? "\x1b[?25l" : "\x1b[?25h"); return 1; }
static int WINAPI c_GetConsoleCursorInfo(HANDLE h, u32 *ci){ (void)h; if(ci){ ci[0]=25; ci[1]=1; } return 1; }
static int WINAPI c_SetConsoleTextAttribute(HANDLE h, u16 a){
  (void)h; static const int ansi[8]={0,4,2,6,1,5,3,7};                                  /* Windows colour bits are BGR, ANSI is RGB */
  int fg=ansi[a&7], bg=ansi[(a>>4)&7]; emit("\x1b[0;"); emit_num((a&8)? 90+fg : 30+fg); kputc(';'); emit_num(((a&0x80)? 100 : 40)+bg); kputc('m'); return 1;
}
/* CONSOLE_SCREEN_BUFFER_INFO: size 0, cursor 4, attributes 8, window (left, top, right, bottom) 10, maximum size 18. The size is that of the
   terminal the program was started from. (Python wraps its input line at the window's width: a wrong one put a \ after every letter.) */
static int WINAPI c_GetConsoleScreenBufferInfo(HANDLE h, u8 *i){
  (void)h; if(!i) return 0; u16 w=cur->con_w? cur->con_w : 80, r=cur->con_h? cur->con_h : 25, *c=(u16*)i;
  memset(i,0,22); c[0]=w; c[1]=r; c[4]=7; c[7]=(u16)(w-1); c[8]=(u16)(r-1); c[9]=w; c[10]=r; return 1;
}
/* Willows extension: the Terminal says how big it is; pid 0: itself, for the programs it starts from now on */
static int WINAPI c_WillowsConsoleSize(u32 pid, int w, int h){
  if(pid>=MAXPROC || w<1 || h<1) return 0; struct proc *p= pid? &procs[pid] : cur; if(!p->used) return 0; p->con_w=(u16)w; p->con_h=(u16)h; return 1;
}
/* moves a part of the screen; the Terminal can only move all of it up, which is what programs use this for (dest: x and y of the new place) */
static int WINAPI c_ScrollConsoleScreenBufferW(HANDLE h, const i16 *rect, const i16 *clip, u32 dest, const void *fill){
  (void)h; (void)clip; (void)fill; if(!rect){ win32_set_last_error(87); return 0; }
  int up=rect[1]-(i16)(dest>>16), rows=cur->con_h? cur->con_h : 25; if(up<=0) return 1;
  if(up>=rows){ emit("\x1b[2J\x1b[H"); return 1; }                          /* everything out of the window: how cmd clears the screen */
  emit("\x1b["); emit_num(up); kputc('S'); return 1;
}
static int WINAPI c_FillConsoleOutputCharacterA(HANDLE h, char ch, DWORD n, u32 coord, DWORD *written){
  (void)h; c_SetConsoleCursorPosition(0,coord); for(DWORD i=0;i<n && i<4000;i++) kputc(ch); c_SetConsoleCursorPosition(0,coord); if(written) *written=n; return 1;
}
static int WINAPI c_FillConsoleOutputAttribute(HANDLE h, u16 a, DWORD n, u32 coord, DWORD *written){ (void)h;(void)a;(void)coord; if(written) *written=n; return 1; }
static int WINAPI c_SetConsoleScreenBufferSize(HANDLE h, u32 s){ (void)h;(void)s; return 1; }
static int WINAPI c_SetConsoleWindowInfo(HANDLE h, BOOL abs_, const void *r){ (void)h;(void)abs_;(void)r; return 1; }
/* Willows extension: the Terminal forwards the keys you type to the program it started (it receives them as window messages) */
/* the terminal passes a key to the console program it runs: vk and the character it typed (either may be 0). As on Windows, one
   console input event carries both (ReadConsoleInput: what ssh and other raw-input programs read); the character also goes to
   the cooked line input (ReadFile, getchar) */
static int WINAPI c_WillowsSendKey(int vk, int ch){ if(vk) ci_key(vk,ch); else if(ch) ci_key(0,ch); if(ch){ int c=ch==13? '\n' : ch; if(c=='\n'||c==8||c>=32) kb_inject((char)c); } return 1; }

#define CO(n) {"kernel32", #n, c_##n}
const struct export con_exports[] = {
  CO(GetNumberOfConsoleInputEvents), CO(ReadConsoleInputA), CO(ReadConsoleInputW), CO(PeekConsoleInputA), CO(PeekConsoleInputW), CO(FlushConsoleInputBuffer),
  CO(SetConsoleCursorPosition), CO(SetConsoleCursorInfo), CO(GetConsoleCursorInfo), CO(SetConsoleTextAttribute), CO(GetConsoleScreenBufferInfo),
  CO(FillConsoleOutputCharacterA), CO(FillConsoleOutputAttribute), CO(SetConsoleScreenBufferSize), CO(SetConsoleWindowInfo), CO(WillowsSendKey), CO(WillowsConsoleSize),
  CO(ScrollConsoleScreenBufferW), {"kernel32","ScrollConsoleScreenBufferA",c_ScrollConsoleScreenBufferW},
};
const unsigned con_nexports = sizeof con_exports / sizeof *con_exports;

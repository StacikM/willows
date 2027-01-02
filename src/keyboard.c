#include "kernel.h"
/* PS/2 keyboard, scancode set 1. Chars go to a ring buffer; vk[] tracks key-down state for GetAsyncKeyState. */
static const char lo[58]="\0\033" "1234567890-=\b\tqwertyuiop[]\n\0asdfghjkl;'`\0\\zxcvbnm,./\0*\0 ";
static const char hi[58]="\0\033" "!@#$%^&*()_+\b\tQWERTYUIOP{}\n\0ASDFGHJKL:\"~\0|ZXCVBNM<>?\0*\0 ";
/* Keyboard layouts. The US tables above are the base; a layout only lists the keys that differ (index = scancode, 0 = same as US).
   Characters below 0x100 are in bytes. AltGr (right Alt) selects a third level. */
#define NSC 0x58
static const unsigned char fr_lo[NSC]={ [0x02]='&',[0x03]=0xE9,[0x04]='"',[0x05]='\'',[0x06]='(',[0x07]='-',[0x08]=0xE8,[0x09]='_',[0x0A]=0xE7,[0x0B]=0xE0,[0x0C]=')',[0x0D]='=',
  [0x10]='a',[0x11]='z',[0x1A]='^',[0x1B]='$',[0x1E]='q',[0x27]='m',[0x28]=0xF9,[0x29]=0xB2,[0x2B]='*',[0x2C]='w',[0x32]=',',[0x33]=';',[0x34]=':',[0x35]='!',[0x56]='<' };
static const unsigned char fr_hi[NSC]={ [0x02]='1',[0x03]='2',[0x04]='3',[0x05]='4',[0x06]='5',[0x07]='6',[0x08]='7',[0x09]='8',[0x0A]='9',[0x0B]='0',[0x0C]=0xB0,[0x0D]='+',
  [0x1A]=0xA8,[0x1B]=0xA3,[0x28]='%',[0x2B]=0xB5,[0x32]='?',[0x33]='.',[0x34]='/',[0x35]=0xA7,[0x56]='>' };
static const u16 fr_ag[NSC]={ [0x03]='~',[0x04]='#',[0x05]='{',[0x06]='[',[0x07]='|',[0x08]='`',[0x09]='\\',[0x0A]='^',[0x0B]='@',[0x0C]=']',[0x0D]='}',[0x12]=0x20AC,[0x1B]=0xA4 };
/* Russian (ЙЦУКЕН). Keys keep the virtual-key codes of the US layout, as on Windows, so that Ctrl+C is where it always was. */
static const u16 ru_10[]=u"йцукенгшщзхъ", ru_1e[]=u"фывапролджэё", ru_2c[]=u"ячсмитьбю";      /* (from scancodes 0x10, 0x1E and 0x2C on) */
static u16 ru_char(int sc, int sh){
  if(sc>=0x02 && sc<=0x0B) return sh? u"!\"№;%:?*()"[sc-2] : 0;            /* (0: as on the US layout) */
  return sc>=0x10 && sc<=0x1B? ru_10[sc-0x10] : sc>=0x1E && sc<=0x29? ru_1e[sc-0x1E] : sc>=0x2C && sc<=0x34? ru_2c[sc-0x2C] : sc==0x35? (sh? ',' : '.') : sc==0x2B || sc==0x56? (sh? '/' : '\\') : 0; }
/* The layouts chosen in Settings > Keyboard: 0 US, 1 French AZERTY, 2 Russian; the first is the one the PC starts with. With more than one,
   Alt+Shift or a click on EN / FR / РУ in the tray goes to the next; with one there is nothing in the tray and nothing to press by mistake. */
int kb_nlayouts=1; static volatile u8 kb_list[3]; static volatile int kb_at;
static volatile int kb_layout;                           /* the first with Latin letters, for passwords */
static void kb_use(const u8 *l, int n){
  int now=kb_list[kb_at], at=0, lat=0; for(int i=n-1;i>=0;i--){ if(l[i]==now) at=i; if(l[i]<2) lat=l[i]; }
  kb_at=0; for(int i=0;i<n;i++) kb_list[i]=l[i]; kb_nlayouts=n; kb_at=at; kb_layout=lat; }
void kb_set_layouts(const char *v){                      /* "us,ru" */
  u8 l[3]; int n=0; while(*v){ int c=*v|32, k= c=='u'? 0 : c=='f' || c=='a'? 1 : c=='r'? 2 : -1; for(int i=0;i<n;i++) if(l[i]==k) k=-1; if(k>=0 && n<3) l[n++]=(u8)k; while(*v && *v!=',') v++; if(*v) v++; }
  if(n) kb_use(l,n); }
void kb_set_latin(int k){ u8 l[3]; int n=0; l[n++]=(u8)k; for(int i=0;i<kb_nlayouts;i++) if(kb_list[i]==2) l[n++]=2; kb_use(l,n); }      /* "layout" and "russian": how it was saved until 2027-01-02 */
void kb_set_russian(int on){ u8 l[3]; int n=0; for(int i=0;i<kb_nlayouts;i++) if(kb_list[i]!=2) l[n++]=kb_list[i]; if(on || !n) l[n++]= on? 2 : 0; kb_use(l,n); }
int kb_layout_at(int i){ return kb_list[i]; }
void kb_switch(void){ if(kb_nlayouts>1){ kb_at=(kb_at+1)%kb_nlayouts; wm_dirty(); } }
int kb_current(void){ return kb_list[kb_at]; }
/* the character a key gives, 0 if none; lay as from kb_current */
static int key_char(int lay, int sc, int sh, int ag, int cl){
  if(sc<=0 || sc>=NSC) return 0;
  if(lay==2){ u16 c=ru_char(sc,sh); if(c) return c>=0x400 && (sh^cl)? (int)ch_upper(c) : c; }
  if(lay==1){ if(ag && fr_ag[sc]) return fr_ag[sc]; int l=fr_lo[sc]; if(l>='a' && l<='z') return sh^cl? l-32 : l; if(l) return sh && fr_hi[sc]? fr_hi[sc] : l; }
  if(sc>=58) return 0; int l=(u8)lo[sc]; return (sh^(cl && l>='a' && l<='z'))? (u8)hi[sc] : l;
}
/* the key's virtual-key code. The signs have codes of their own (VK_OEM_...): a '.' is not 0x2E, which is the Delete key */
static int key_vk(int lay, int sc){
  static const u8 us[NSC]={ [0x0C]=0xBD,[0x0D]=0xBB,[0x1A]=0xDB,[0x1B]=0xDD,[0x27]=0xBA,[0x28]=0xDE,[0x29]=0xC0,[0x2B]=0xDC,[0x33]=0xBC,[0x34]=0xBE,[0x35]=0xBF,[0x37]=0x6A,[0x56]=0xE2 };
  static const u8 fr[NSC]={ [0x0C]=0xDB,[0x1A]=0xDD,[0x1B]=0xBA,[0x28]=0xC0,[0x29]=0xDE,[0x32]=0xBC,[0x33]=0xBE,[0x34]=0xBF,[0x35]=0xDF };
  if(sc<=0 || sc>=NSC) return 0; if(lay==1){ int l=fr_lo[sc]; if(l>='a' && l<='z') return l-32; if(fr[sc]) return fr[sc]; }
  if(us[sc]) return us[sc]; int c= sc<58? (u8)lo[sc] : 0; return c>='a' && c<='z'? c-32 : c=='\n'? 0x0D : c;
}
/* for programs (gdi.inc: MapVirtualKey, ToUnicode): the key that has a code, 0 if no typing key has; the character it gives */
int kb_key_of(int lay, int code){ for(int sc=1;sc<NSC;sc++) if(key_vk(lay,sc)==code) return sc; return 0; }
int kb_vk_of(int lay, int sc){ return key_vk(lay,sc); }
int kb_char_of(int lay, int sc, int sh, int ag, int cl){ int c=key_char(lay,sc,sh,ag,cl); return c=='\n'? 13 : c; }
/* the number pad, as numbers (Num Lock on, as the PC starts) or as arrows, Home, End... */
static int numlock=1; static const u8 pad_num[13]={0x67,0x68,0x69,0x6D,0x64,0x65,0x66,0x6B,0x61,0x62,0x63,0x60,0x6E}, pad_nav[13]={0x24,0x26,0x21,0x6D,0x25,0x0C,0x27,0x6B,0x23,0x28,0x22,0x2D,0x2E};
static volatile u8 vk[256]; static volatile char buf[64]; static volatile u32 head, tail;
volatile int kb_desktop;
static int shift, ctrl, caps, ext, altgr;
/* key events for the window manager: vk (bits 0-7), the character typed (8-23, key-down only), and releases (24), which become WM_KEYUP:
   programs track keys with them (Firefox stopped taking typed text after a Ctrl+T whose release it never saw). Shift, Ctrl, Alt as they
   were at this key (25-27), its scancode (32-39, 40: an extended one), the character of the Latin layout (48-55, for passwords) */
static volatile u64 evq[64]; static volatile u32 ehead, etail; static int ev_sc;
static void push_evt(u64 e){ u32 n=(ehead+1)&63; if(n!=etail){ evq[ehead]=e|(u64)((vk[0x10]!=0)|(vk[0x11]!=0)<<1|(vk[0x12]!=0)<<2)<<25|(u64)ev_sc<<32; ehead=n; } }
static void push_ev(int vk,int ch,int latin){ push_evt((u64)(vk&0xFF)|(u64)(ch&0xFFFF)<<8|(u64)(latin&0xFF)<<48); }
static void push_up(int vk){ push_evt((u64)(vk&0xFF)|1ull<<24); }
u8 kb_event_mods; int kb_event_sc, kb_event_latin;                       /* ... of the event kb_event2 gave last */
int kb_event2(int *vk,int *ch,int *up){ if(ehead==etail) return 0; u64 e=evq[etail]; etail=(etail+1)&63; *vk=(int)(e&0xFF); *ch=(int)((e>>8)&0xFFFF); *up=(int)((e>>24)&1);
  kb_event_mods=(u8)((e>>25)&7); kb_event_sc=(int)((e>>32)&0x1FF); kb_event_latin=(int)((e>>48)&0xFF); return 1; }
int kb_event(int *vk,int *ch){ int up; while(kb_event2(vk,ch,&up)) if(!up) return 1; return 0; }   /* key-downs only */
void kb_flush(void){ tail=head; etail=ehead; }

/* A PC without a PS/2 controller (most new ones; their keyboards are USB, usb.c) reads 0xFF from its ports: the status register
   then always says "data waiting", and draining it never ends. */
int ps2_present(void){ return inb(0x64)!=0xFF; }
static int ps2_on, ps2_alive=1, ps2_full; static u32 ps2_rescued, ps2_bytes[2];      /* see ps2_drain */
void keyboard_init(void){
  if(!ps2_present()){ kdbg("  [kbd] no PS/2 controller\n"); return; }
  for(int i=0;i<64 && (inb(0x64)&1);i++) inb(0x60);
  outb(0x21, inb(0x21)&~2);              /* unmask IRQ1 */
  ps2_on=1;
}
static void push(u32 c){ char t[4]; int l=u8put(t,c); if(((tail-head-1)&63)<(u32)l) return; for(int i=0;i<l;i++){ buf[head]=t[i]; head=(head+1)&63; } }      /* (the whole character or nothing) */

/* The keyboard and the mouse or touchpad share one controller with one byte of room, and its interrupts are edges: the controller sends
   nothing more, from either device, until that byte is read. One missed interrupt therefore silenced both for good (seen on an Acer
   laptop, in the middle of a finger movement). So every interrupt reads whatever is there, for whichever device it is (status bit 5),
   and the timer looks for a byte left behind. */
static int ps2_drain(void){
  int n=0;
  for(;n<32;n++){
    u8 s=inb(0x64); if(!(s&1) || s==0xFF) break;
    u8 b=inb(0x60); int aux=(s>>5)&1; ps2_bytes[aux]++;
    if(aux) mouse_byte(b); else keyboard_scancode(b);
  }
  return n;
}
/* How held keys repeat (Settings > Keyboard). A PS/2 keyboard does it itself and is told with command 0xF3; for USB ones usb.c does it */
u32 kb_rep_delay=500, kb_rep_every=33;
static int kbd_send(u8 v){                               /* 1 when the keyboard acknowledged it; interrupts are off */
  for(int i=0;i<20000 && (inb(0x64)&2);i++); outb(0x60,v);
  for(int i=0;i<40000;i++){                              /* (reading a port takes about 1 us: up to 40 ms) */
    u8 s=inb(0x64); if(!(s&1) || s==0xFF) continue;
    u8 b=inb(0x60); if(s&0x20) mouse_byte(b); else if(b==0xFA) return 1; else if(b==0xFE) return 0; else keyboard_scancode(b); }
  return 0;
}
int kb_setting(const char *k, int v){
  u32 d=kb_rep_delay, e=kb_rep_every;
  if(!stricmp(k,"key_delay")) kb_rep_delay= v<200? 200 : v>1000? 1000 : (u32)v; else if(!stricmp(k,"key_rate")) kb_rep_every=1000/(v<2? 2 : v>30? 30 : (u32)v); else return 0;
  if(!ps2_on || (d==kb_rep_delay && e==kb_rep_every)) return 1;
  static const u16 every[]={33,37,42,46,50,54,58,63,67,75,83,92,100,109,116,125,133,149,167,182,200,217,233,250,270,303,333,370,400,435,476,500};     /* the 32 rates it knows, in ms */
  u8 r=0; while(r<31 && every[r]<kb_rep_every) r++;
  u32 w=(kb_rep_delay+125)/250; w= w<1? 1 : w>4? 4 : w;
  u64 fl; __asm__ volatile("pushf; pop %0; cli":"=r"(fl)); int ok=kbd_send(0xF3) && kbd_send((u8)(r|(w-1)<<5)); if(fl&0x200) __asm__ volatile("sti");
  if(!ok) kdbg("  [kbd] the keyboard does not take a repeat rate\n");
  return 1;
}
void ps2_irq(void){ ps2_alive=1; ps2_full=0; ps2_drain(); }
void ps2_tick(void){                                     /* every millisecond, from the timer interrupt */
  if(!ps2_on) return;
  if(!(inb(0x64)&1)){ ps2_full=0; return; }
  if(ps2_alive && !ps2_full){ ps2_full=1; return; }      /* its interrupt may be about to come; when they stopped coming, do not wait for them */
  ps2_full=0; ps2_alive=0;
  if(ps2_drain() && ps2_rescued++<5) kdbg("  [ps2!] a keyboard or touchpad interrupt was missed; carrying on without it\n");
}
void ps2_log_state(void){
  if(!ps2_on) return;
  u64 fl; __asm__ volatile("pushf; pop %0; cli":"=r"(fl));
  outb(0x20,0x0B); outb(0xA0,0x0B); u8 s0=inb(0x20), s1=inb(0xA0);       /* in service */
  outb(0x20,0x0A); outb(0xA0,0x0A); u8 r0=inb(0x20), r1=inb(0xA0);       /* requested */
  u8 st=inb(0x64), m0=inb(0x21), m1=inb(0xA1);
  if(fl&0x200) __asm__ volatile("sti");
  kdbg("  [ps2] %u bytes from the keyboard, %u from the mouse, %u missed interrupts; status %x; 8259s: masked %x %x, requested %x %x, in service %x %x\n",
       ps2_bytes[0],ps2_bytes[1],ps2_rescued,st,m0,m1,r0,r1,s0,s1);
}
/* one byte of scancode set 1: from the PS/2 keyboard, or translated from a USB keyboard's reports (usb.c) */
void keyboard_scancode(u8 sc){
  if(sc==0xE0){ ext=1; return; }
  int up=sc&0x80; sc&=0x7F; int e=ext; ext=0;
  int code=0, pad=0, lay=kb_current(); ev_sc=sc|(e? 0x100 : 0);
  static int combo;                                                        /* Alt and Shift pressed together and nothing else: the other layout, once one is released (Alt+Shift+Tab is not for us) */
  if(!e && (sc==0x38 || sc==0x2A || sc==0x36)){ if(up){ if(combo) kb_switch(); combo=0; } else combo= sc==0x38? vk[0x10]!=0 : vk[0x12]!=0; } else if(!up) combo=0;
  if(e){ switch(sc){ case 0x38: altgr=!up; break; case 0x48: code=0x26; break; case 0x4B: code=0x25; break; case 0x4D: code=0x27; break;
                     case 0x50: code=0x28; break; case 0x1D: code=0x11; break;
                     case 0x47: code=0x24; break; case 0x4F: code=0x23; break; case 0x53: code=0x2E; break;
                     case 0x49: code=0x21; break; case 0x51: code=0x22; break; case 0x52: code=0x2D; break;
                     case 0x1C: code=0x0D; pad=13; break; case 0x35: code=0x6F; pad='/'; break;
                     case 0x20: code=0xAD; break; case 0x2E: code=0xAE; break; case 0x30: code=0xAF; break; } }       /* mute, volume down, up */
  else if(sc==0x2A||sc==0x36){ shift=!up; code=0x10; }
  else if(sc==0x1D){ ctrl=!up; code=0x11; }
  else if(sc==0x38){ code=0x12; }                                          /* (left) Alt */
  else if(sc==0x3A){ if(!up) caps^=1; code=0x14; }
  else if(sc==0x58 && ctrl && shift && vk[0x12]){ if(!up && !panic_key) panic_key=ticks|1; return; }      /* Ctrl+Alt+Shift+F12: the panic screen, now (proc.c), for a PC that hangs */
  else if(sc==0x58 && ctrl){ if(!up) debug_dump_request=1; return; }     /* Ctrl+F12: dump processes and threads to the serial log (thread.c) */
  else if(sc>=0x3B && sc<=0x44) code=0x70+(sc-0x3B);                       /* F1..F10 */
  else if(sc==0x57 || sc==0x58) code= sc==0x57? 0x7A : 0x7B;              /* F11, F12 */
  else if(sc==0x45){ if(!up) numlock^=1; code=0x90; }
  else if(sc>=0x47 && sc<=0x53){ int n=numlock!=(shift!=0); code= n? pad_num[sc-0x47] : pad_nav[sc-0x47]; if(n || code>=0x60) pad= sc==0x53? (lay==2? ',' : '.') : "789-456+1230"[sc-0x47];
    if(up){ for(int k=0;k<2;k++){ int o= k? pad_num[sc-0x47] : pad_nav[sc-0x47]; if(vk[o]) code=o; } } }      /* (Shift or Num Lock may have changed since it went down) */
  else code=key_vk(lay,sc);
  if(code) vk[code]=!up;
  if(up){ if(code) push_up(code); return; }
  int c= pad? pad : e || (code>=0x10 && code<=0x14) || code>=0x70? 0 : key_char(lay,sc,shift,altgr,caps), latin= pad? pad : key_char(kb_layout,sc,shift,altgr,caps);
  if(code>=0xBA) c=key_char(lay,sc,shift,altgr,caps);                      /* (the signs' codes lie above the function keys') */
  if(!c){ if(code) push_ev(code,0,0); return; }                              /* arrows, Home/End/Delete, modifiers, F keys */
  if(!ctrl) tp_typed();
  if(ctrl && code>='A' && code<='Z' && !altgr) c=code-'A'+1;
  if(!kb_desktop) push(c==13? '\n' : (u32)c);               /* desktop mode: the window manager routes keys */
  push_ev(code, c=='\n'? 13 : c, latin=='\n'? 13 : latin);
}
void kb_inject(u32 c){ push(c); }
/* Console input events (ReadConsoleInput): every key with its virtual-key code, arrows and function keys included. A key-up follows each key-down. */
struct cikey { u16 vk, ch; u8 down; u16 ctrl; };
static struct cikey ciq[128]; static u8 cih, cit;
void ci_push(int vkc, int ch, int down){
  u8 n=(cih+1)&127; if(n==cit) return;
  u16 st=0; if(ctrl) st|=0x8; if(shift) st|=0x10; if(caps) st|=0x80; if(vkc>=0x21 && vkc<=0x28) st|=0x100;       /* LEFT_CTRL, SHIFT, CAPSLOCK_ON, ENHANCED_KEY (arrows, Home/End...) */
  ciq[cih].vk=(u16)vkc; ciq[cih].ch=(u16)ch; ciq[cih].down=(u8)down; ciq[cih].ctrl=st; cih=n;
}
void ci_key(int vkc, int ch){ ci_push(vkc,ch,1); ci_push(vkc,ch,0); }
int ci_count(void){ return (cih-cit)&127; }
int ci_pop(int *vkc, int *ch, int *down, int *st, int remove){ if(cih==cit) return 0; *vkc=ciq[cit].vk; *ch=ciq[cit].ch; *down=ciq[cit].down; *st=ciq[cit].ctrl; if(remove) cit=(cit+1)&127; return 1; }
void ci_flush(void){ cit=cih; }
int kb_poll(void){ return head!=tail; }
int kb_getc(void){
  while(head==tail) idle_wait();
  char c=buf[tail]; tail=(tail+1)&63; return (u8)c;
}
int kb_vk(int k){ return (k>=0&&k<256)? vk[k] : 0; }

/* Cooked line input with echo + backspace; result ends with "\r\n" like a Windows console. */
int kb_readline(char *out,int max){
  int n=0;
  for(;;){
    int c=kb_getc();
    if(c=='\n'){ kputc('\n'); if(n<max) out[n++]='\r'; if(n<max) out[n++]='\n'; return n; }
    if(c=='\b'){ if(n){ n=u8back(out,n); kputs("\b \b"); } continue; }
    if(c>=32 && c!=127 && n<max-2){ out[n++]=(char)c; kputc((char)c); }
  }
}

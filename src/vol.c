#include "kernel.h"
/* USB drives as D:, E:, ... Every partition with a file system fat.rs can read (FAT12, FAT16, FAT32, exFAT) gets the first free letter
   when the drive is plugged in, and loses it when the drive is pulled out. fs.c has the names and the contents. Everything else on a drive
   stays whole even when it is pulled out in the middle of a write (fatwrite.rs); a message says when all of it is on the drive.
   A stick with another copy of Willows on it is a drive with the files saved there (wfs.rs), only to be read; the disk this Willows was
   started from is C:. */
#define USB0 16                                                           /* disk.c: 16-23 are the USB drives */
#define MAXVOL 8
static struct vol_drive vols[MAXVOL]; static u32 seen[8], ids;             /* seen: which drive (usb_disk_plug) was last looked at in each place */
struct part { u64 start, sectors; u32 kind, pad; };                       /* src/rust/src/parts.rs */
int parts_read(const u8 *head, u64 len, u64 total, struct part *out, u64 max); void parts_name(const u8 *b, u64 len, char *out, u64 max);

static struct vol_drive *by_id(u32 id){ for(int i=0;i<MAXVOL;i++) if(vols[i].id==id && id) return &vols[i]; return 0; }
const struct vol_drive *vol_drive(int letter){ for(int i=0;i<MAXVOL;i++) if(vols[i].id && vols[i].name[0]==letter) return &vols[i]; return 0; }
static int there(const struct vol_drive *v){ return v && usb_disk_plug(v->disk-USB0)==v->plug; }     /* (pulled out, but vol_service has not been here yet) */
int vol_read(u32 id, const struct vnode *f, u64 pos, void *buf, u64 n){ struct vol_drive *v=by_id(id); return there(v)? (v->wfs? wfs_read : fat_read)(v->v,f,pos,buf,n) : -1; }
int vol_list(u32 id, const struct vnode *dir, void *ctx, void (*each)(void*,const char*,int,u64,u64,const struct vnode*)){ struct vol_drive *v=by_id(id); return there(v)? (v->wfs? wfs_list : fat_list)(v->v,dir,ctx,each) : 0; }

/* ---- writing ---- */
static struct vol_drive *pen(u32 id, u32 *err){                             /* the drive, if it can be written */
  struct vol_drive *v=by_id(id); *err= !there(v)? 1117 : v->wfs || !fat_writable(v->v)? 19 : 0; if(*err) return 0;      /* ERROR_IO_DEVICE, ERROR_WRITE_PROTECT */
  v->changed=ticks|1; v->closing=0; return v; }
int vol_writable(u32 id){ struct vol_drive *v=by_id(id); return there(v) && !v->wfs && fat_writable(v->v); }
u64 vol_free(u32 id){ if(!vol_writable(id)) return 0; void *v=by_id(id)->v; while(fat_scan(v)); return fat_free(v); }
u64 vol_max(u32 id){ return vol_writable(id)? fat_max(by_id(id)->v) : 0; }
u32 vol_create(u32 id, const struct vnode *above, struct vnode *dir, const char *name, int folder, u64 time, struct vnode *out){ u32 e; struct vol_drive *v=pen(id,&e); return v? fat_create(v->v,above,dir,name,folder,time,out) : e; }
u32 vol_remove(u32 id, const struct vnode *dir, const struct vnode *f, int folder){ u32 e; struct vol_drive *v=pen(id,&e); return v? fat_remove(v->v,dir,f,folder) : e; }
u32 vol_rename(u32 id, const struct vnode *from, struct vnode *f, const struct vnode *above, struct vnode *to, const char *name){ u32 e; struct vol_drive *v=pen(id,&e); return v? fat_rename(v->v,from,f,above,to,name) : e; }
void *vol_store(u32 id, u64 size, u32 *err){ struct vol_drive *v=pen(id,err); return v? fat_store(v->v,size,err) : 0; }
u32 vol_fill(u32 id, void *s, u64 pos, const void *buf, u64 n){ u32 e; struct vol_drive *v=pen(id,&e); return v? fat_fill(v->v,s,pos,buf,n) : e; }
u32 vol_finish(u32 id, void *s, const struct vnode *dir, struct vnode *f, u64 time){ u32 e; struct vol_drive *v=pen(id,&e); if(!v){ v=by_id(id); fat_abort(v? v->v : 0,s); return e; } return fat_finish(v->v,s,dir,f,time); }
void vol_abort(u32 id, void *s){ struct vol_drive *v=by_id(id); fat_abort(v? v->v : 0,s); }
int vol_settled(u32 id){ struct vol_drive *v=by_id(id); return !there(v) || usb_settled(v->disk-USB0); }
static const char *called(const struct vol_drive *v){ return v->label[0]? v->label : tr("USB drive"); }
/* A file that a program is through with cannot be saved after all: nobody is there to be told but the user */
void vol_trouble(u32 id, const char *file, u32 err){
  struct vol_drive *v=by_id(id); char t[260]; if(!v) return; if(strlen(file)>90) file="...";
  ksnprintf(t,sizeof t,tr(err==112? "%s is not saved: there is not enough room on %s (%s)" : err==223? "%s is not saved: it is too big for %s (%s)" : "%s is not saved: %s (%s) does not take it"),file,called(v),v->name);
  kdbg("  [usb!] %s on %s: not saved, error %u\n",file,v->name,err); tray_note_usb(t); }
static void rest(struct vol_drive *v){                                      /* once everything is written: say so on the drive, have it empty its cache, and tell the user */
  int ix=v->disk-USB0; char t[200];
  if(usb_write_failed(ix) || (!v->wfs && !fat_writable(v->v))){ v->changed=0; v->closing=0; kdbg("  [usb!] %s did not take a write\n",v->name); ksnprintf(t,sizeof t,tr("Something could not be saved on %s (%s). Plug it in again and check your files."),called(v),v->name); tray_note_usb(t); return; }
  if(fs_vol_unsaved(v->id)){ v->closing=0; return; }
  if(!v->closing){ if((u32)(ticks-v->changed)>1200){ fat_quiet(v->v); v->closing=1; } return; }
  if(!usb_settled(ix)) return;
  v->closing=0; v->changed=0; kdbg("  [usb] %s: everything is saved\n",v->name);
  ksnprintf(t,sizeof t,tr("Everything is saved on %s (%s): you can pull it out now"),called(v),v->name); tray_note_usb(t); }
void vol_flush(void){ fs_vol_save(1); for(int i=0;i<MAXVOL;i++) if(vols[i].id && vols[i].changed && there(&vols[i])) fat_quiet(vols[i].v); }      /* before the PC is turned off (then disk_drain) */

static struct vol_drive *letter(int d,u64 sectors, void *h, int wfs, const struct vnode *root){
  struct vol_drive *v=0; for(int i=0;i<MAXVOL && !v;i++) if(!vols[i].id) v=&vols[i];
  if(!v){ if(wfs) wfs_close(h); else fat_close(h); return 0; }
  int l='D'; while(vol_drive(l)) l++;
  *v=(struct vol_drive){.id=++ids,.disk=d,.plug=usb_disk_plug(d-USB0),.wfs=(u8)wfs,.v=h,.bytes=sectors*512,.name={(char)l,':',0}};
  fs_mount(v->name,v->id,root); if(wfs) ksnprintf(v->label,sizeof v->label,"Willows"); else fat_label(h,v->label,sizeof v->label);    /* (the label is an entry of the root folder on many drives) */
  kdbg("  [usb] %s is %s, %u MB%s\n",disk_name(d),v->name,(u32)(v->bytes>>20),wfs? ", the files of another Willows" : "");
  return v;
}
static struct vol_drive *mount(int d, u64 base, u64 sectors){ struct vnode root; void *h=fat_open(d,base,sectors,&root); return h? letter(d,sectors,h,0,&root) : 0; }
static void unmount(struct vol_drive *v){
  int lost=fs_unmount(v->id); char t[200];
  if(lost || v->changed){ kdbg("  [usb!] %s was pulled out too early: %d files were not saved yet\n",v->name,lost); ksnprintf(t,sizeof t,tr("%s (%s) was pulled out too early: the last files are not saved on it"),called(v),v->name); tray_note_usb(t); }
  if(v->wfs) wfs_close(v->v); else fat_close(v->v); v->id=0; }
static void ready(const struct vol_drive *v){ char t[200]; ksnprintf(t,sizeof t,tr("%s (%s) is ready: open it in Files"),v->label[0]? v->label : tr("USB drive"),v->name); tray_note_usb(t); }
/* The list of a Willows stick's files is all over it, and there can be thousands: it is read a little in every round of the main loop */
static struct { void *v; int quiet; } scans[8];
static void scan_some(int i){
  u32 t=ticks; while(ticks-t<15) if(!wfs_scan(scans[i].v)){
    struct vol_drive *v=letter(USB0+i,disk_sectors(USB0+i),scans[i].v,1,&(struct vnode){0}); scans[i].v=0;
    if(v && !scans[i].quiet) ready(v);
    return; }
}
static void look(int d, int quiet){
  static u8 b[136*512]; static struct part p[16]; u64 total=disk_sectors(d); char t[200], what[40]="";
  if(d==fs_disk()) return;
  if(fs_willows_disk(d,0)){ scans[d-USB0].v=wfs_open(d,total); scans[d-USB0].quiet=quiet; return; }      /* (0: nothing is saved there yet) */
  struct vol_drive *first=mount(d,0,total); int n=0, r= first? 1 : disk_read(d,0,136,b);
  if(!first && !r){                                                       /* no file system on the whole drive: its partitions */
    n=parts_read(b,34*512,total,p,16); if(n<=0) parts_name(b,sizeof b,what,sizeof what);
    for(int i=0;i<n;i++){ struct vol_drive *v=mount(d,p[i].start,p[i].sectors); if(!first) first=v; }
    for(int i=0;i<n && !first;i++){ if(p[i].start<=0xFFFFFFFFu-136 && !disk_read(d,(u32)p[i].start,136,b)) parts_name(b,sizeof b,what,sizeof what); if(what[0]) break; } }
  if(first){ if(!quiet) ready(first); return; }
  { ksnprintf(t,sizeof t,tr(what[0]? "This USB drive is %s: Willows can't open that yet" : "This USB drive can't be read"),what); kdbg("  [usb] %s: nothing on it that can be read (%s)\n",disk_name(d),r? "it does not answer" : what); }
  if(!quiet) tray_note_usb(t);
}
void vol_service(void){                                                    /* the main loop */
  static int started;
  for(int i=0;i<8;i++){ u32 now= usb_disk_ok(i)? usb_disk_plug(i) : 0; if(now==seen[i]){ if(scans[i].v) scan_some(i); continue; }
    if(scans[i].v){ wfs_close(scans[i].v); scans[i].v=0; }
    for(int k=0;k<MAXVOL;k++) if(vols[k].id && vols[k].disk==USB0+i) unmount(&vols[k]);
    seen[i]=now; if(now){ if(USB0+i!=fs_disk()) usb_write_failed(i); look(USB0+i,!started); } }
  started=1; fs_vol_save(0);
  for(int k=0;k<MAXVOL;k++){ struct vol_drive *v=&vols[k]; if(!v->id || v->wfs || !there(v)) continue;
    if(v->changed) rest(v); else if(disk_ready(v->disk)) fat_scan(v->v); }                          /* (how much room there is takes a while to find out: a little in every round) */
}

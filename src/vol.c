#include "kernel.h"
/* USB drives as D:, E:, ... Every partition with a file system fat.rs can read (FAT12, FAT16, FAT32, exFAT) gets the first free letter
   when the drive is plugged in, and loses it when the drive is pulled out. They are only read, never written: a drive can be pulled out
   at any moment without harm, and a mistake here cannot cost anybody their files. fs.c has the names and the contents.
   A stick with another copy of Willows on it is a drive with the files saved there (wfs.rs); the disk this Willows was started from is C:. */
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

static struct vol_drive *letter(int d, u64 sectors, void *h, int wfs, const struct vnode *root){
  struct vol_drive *v=0; for(int i=0;i<MAXVOL && !v;i++) if(!vols[i].id) v=&vols[i];
  if(!v){ if(wfs) wfs_close(h); else fat_close(h); return 0; }
  int l='D'; while(vol_drive(l)) l++;
  *v=(struct vol_drive){.id=++ids,.disk=d,.plug=usb_disk_plug(d-USB0),.wfs=(u8)wfs,.v=h,.bytes=sectors*512,.name={(char)l,':',0}};
  fs_mount(v->name,v->id,root); if(wfs) ksnprintf(v->label,sizeof v->label,"Willows"); else fat_label(h,v->label,sizeof v->label);    /* (the label is an entry of the root folder on many drives) */
  kdbg("  [usb] %s is %s, %u MB%s\n",disk_name(d),v->name,(u32)(v->bytes>>20),wfs? ", the files of another Willows" : "");
  return v;
}
static struct vol_drive *mount(int d, u64 base, u64 sectors){ struct vnode root; void *h=fat_open(d,base,sectors,&root); return h? letter(d,sectors,h,0,&root) : 0; }
static void unmount(struct vol_drive *v){ fs_unmount(v->id); if(v->wfs) wfs_close(v->v); else fat_close(v->v); v->id=0; }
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
    seen[i]=now; if(now) look(USB0+i,!started); }
  started=1;
}

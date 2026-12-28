#include "kernel.h"
/* Every kind of disk under one numbering: 0 the old IDE disk (ata.c), 1-8 SATA drives (ahci.c), 16-23 USB drives (usb.c). Saving
   (fs.c) and installing (install.c) use only these. Writes may still be on their way when disk_write returns; reads see them. */
#define SATA(d) ((d)>=1 && (d)<=8)
#define USB(d) ((d)>=16 && (d)<24)
int disk_exists(int d){ return d==0? ata_sectors()>0 : SATA(d)? ahci_ok(d-1) : USB(d)? usb_disk_ok(d-16) : 0; }
int disk_next(int d){ for(d++;d<24;d++) if(disk_exists(d)) return d; return -1; }          /* start with -1; -1: no more */
int disk_is_usb(int d){ return USB(d); }
/* disk_doing: for the log, when something held everything up (stall_check in proc.c) */
int disk_read(int d, u32 lba, u32 n, void *b){ disk_doing="reading"; int r= d==0? ata_read(lba,n,b) : SATA(d)? ahci_read(d-1,lba,n,b) : usb_disk_read(d-16,lba,n,b); disk_doing=0; return r; }
int disk_write(int d, u32 lba, u32 n, const void *b){ disk_doing="writing"; int r= d==0? ata_write(lba,n,b) : SATA(d)? ahci_write(d-1,lba,n,b) : usb_disk_write(d-16,lba,n,b); disk_doing=0; return r; }
u64 disk_sectors(int d){ return d==0? ata_sectors() : SATA(d)? ahci_sectors(d-1) : usb_disk_sectors(d-16); }
const char *disk_name(int d){ return d==0? "IDE disk" : SATA(d)? ahci_name(d-1) : usb_disk_name(d-16); }
const char *disk_serial(int d){ return SATA(d)? ahci_serial(d-1) : ""; }
u32 disk_queued(int d){ return SATA(d)? ahci_queued(d-1) : USB(d)? usb_write_queued() : 0; }       /* bytes on their way */
int disk_busy(int d){ return SATA(d)? ahci_busy(d-1) : USB(d)? usb_write_busy() : 0; }                  /* writes are queued or under way */
/* Can a read start at once? If not, the write under way is the last one for the moment: reads go before the writes that are queued (and
   see what is in them). A program that waits must not wait in disk_read, where everything stands still, but ask this until it is 1. */
int disk_ready(int d){ return SATA(d)? ahci_ready(d-1) : USB(d)? usb_read_ready() : 1; }
int disk_write_failed(int d){ return SATA(d)? ahci_failed(d-1) : USB(d)? usb_write_failed() : 0; }  /* since the last time this was asked */
void disk_pump(void){ usb_write_pump(); ahci_pump(); }
void disk_drain(void){ disk_doing="emptying its cache"; usb_disk_drain(); ahci_drain(); disk_doing=0; }                                           /* everything on the disks for good */

/* Sector 2046, in the gap before the first partition: what tools/mkdisk.sh wrote about this copy of Willows - a number that tells two
   Willows disks in one PC apart (0 on a stick; the installer gives an installed one its own, and writes the same number into
   boot/grub/disk.cfg, from where it comes back on the kernel's command line), when it was built, and the version as text. */
int disk_info(int d, struct disk_info *o){
  static u8 s[512]; memset(o,0,sizeof *o); if(disk_read(d,DISK_INFO_LBA,1,s) || *(u32*)s!=0x44494C57) return 0;       /* "WLID" */
  o->id=*(u32*)(s+4); o->built=*(u64*)(s+8); memcpy(o->version,s+16,sizeof o->version-1); return 1;
}

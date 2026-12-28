#include "kernel.h"
/* The brightness of a laptop's screen. The backlight is dimmed by switching it on and off very fast; how much of the time it is on
   (the duty) is set in the graphics chip or, on some laptops, by the firmware's own code (ACPI _BCM, acpi.c).

   Intel graphics with a chipset of the 8, 9, 100 or 200 series (2013 to about 2018): two registers in the chipset's display part,
   as Linux's i915 driver uses them (intel_backlight.c, lpt_*). The firmware has already set up the frequency; only the duty is
   changed here. Newer and older Intel chips keep it elsewhere and are left to ACPI. */
#define CPU_CTL2 0x48250                                            /* bit 31: the processor's side sets the duty, in CPU_CTL ... */
#define CPU_CTL  0x48254
#define PCH_CTL1 0xC8250                                            /* bit 31: on; bit 30: ... unless this says the chipset's own does */
#define PCH_CTL2 0xC8254                                            /* upper half: the period, lower half: the duty */
#define FLOOR 4                                                      /* percent at the slider's end: a black screen would be hard to undo */
static u32 pci_rd(u8 b, u8 d, u8 f, u8 o){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); return inl(0xCFC); }
static volatile u8 *cpu, *pch; static u32 period; static int on_cpu;
static volatile u32 *duty_reg(void){ return (volatile u32 *)(on_cpu? cpu+(CPU_CTL&0xFFF) : pch+(PCH_CTL2&0xFFF)); }

void backlight_init(void){
  u32 id=pci_rd(0,2,0,0); if((id&0xFFFF)!=0x8086 || (pci_rd(0,2,0,8)>>24)!=3) return;
  u32 isa=pci_rd(0,31,0,0)>>16, kind=isa&0xFF80; int lpt= kind==0x8C00 || kind==0x9C00 || kind==0x8C80 || kind==0x9C80, spt= kind==0xA100 || kind==0x9D00 || kind==0xA280;
  if(!lpt && !spt){ kdbg("  [backlight] Intel graphics %x with chipset %x: left to the firmware\n",id>>16,isa); return; }
  u32 lo=pci_rd(0,2,0,0x10), hi=pci_rd(0,2,0,0x14); u64 base=lo&~15u; if((lo&6)==4) base|=(u64)hi<<32;
  if((lo&1) || !base || !(pci_rd(0,2,0,4)&2)) return;
  cpu=mm_map_dev(base+(CPU_CTL2&~0xFFFu),0x1000,0); pch=mm_map_dev(base+(PCH_CTL1&~0xFFFu),0x1000,0); if(!cpu || !pch) return;
  u32 c1=*(volatile u32 *)(pch+(PCH_CTL1&0xFFF)), c2=*(volatile u32 *)(pch+(PCH_CTL2&0xFFF)), p2=*(volatile u32 *)(cpu+(CPU_CTL2&0xFFF));
  on_cpu= lpt && (c1>>31) && !(c1&(1u<<30)) && (p2>>31);
  u32 d=*duty_reg()&0xFFFF;
  kdbg("  [backlight] Intel graphics %x, chipset %x: control %x, period and duty %x, processor %x, duty %x\n",id>>16,isa,c1,c2,p2,d);
  if(c1==0xFFFFFFFFu || !(c1>>31) || (c2>>16)<16 || d>(c2>>16)) return;   /* not in use (a desktop PC, or driven some other way) */
  period=c2>>16;
}
int backlight_get(void){
  if(!period) return acpi_backlight_get();
  u32 p=((*duty_reg()&0xFFFF)*100+period/2)/period; return p<1? 1 : p>100? 100 : (int)p;
}
void backlight_set(int p){
  if(p<FLOOR) p=FLOOR; if(p>100) p=100;
  if(!period){ acpi_backlight_set(p); return; }
  volatile u32 *r=duty_reg(); *r=(*r&0xFFFF0000u)|(period*(u32)p/100);
}

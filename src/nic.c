#include "kernel.h"
/* The network card: whichever driver finds one (e1000.c, rtl8168.c). net.c only uses these. */
int e1000_init(u8 mac[6]); int e1000_send(const void *frame, u32 len); const u8 *e1000_rx(u32 *len); void e1000_rx_done(void); int e1000_link(void);
int rtl_init(u8 mac[6]); int rtl_send(const void *frame, u32 len); const u8 *rtl_rx(u32 *len); void rtl_rx_done(void); int rtl_link(void); void rtl_log_state(void);
/* Wi-Fi (wifi.c) comes later, when someone connects: it is used while no cable is plugged in. nic_link decides, so net.c, which asks
   it twice a second, has to look at nic_address after it: a change means another network. */
static enum { NONE, E1000, RTL, WIFI } wired, kind; static u8 wired_mac[6];
int nic_init(u8 mac[6]){ kind=wired= e1000_init(mac)? E1000 : rtl_init(mac)? RTL : NONE; memcpy(wired_mac,mac,6); return kind!=NONE; }
const char *nic_name(void){ return kind==E1000? "Intel e1000" : kind==RTL? "Realtek RTL8168" : kind==WIFI? "Wi-Fi" : "none"; }
void nic_address(u8 mac[6]){ if(kind==WIFI) wifi_mac(mac); else memcpy(mac,wired_mac,6); }
int nic_send(const void *frame, u32 len){ return kind==E1000? e1000_send(frame,len) : kind==RTL? rtl_send(frame,len) : kind==WIFI? wifi_send(frame,len) : -1; }
const u8 *nic_rx(u32 *len){ return kind==E1000? e1000_rx(len) : kind==RTL? rtl_rx(len) : kind==WIFI? wifi_rx(len) : 0; }
void nic_rx_done(void){ if(kind==E1000) e1000_rx_done(); else if(kind==RTL) rtl_rx_done(); else if(kind==WIFI) wifi_rx_done(); }
int nic_link(void){                                                      /* Mbit/s, 0 with neither a cable nor Wi-Fi */
  int l= wired==E1000? e1000_link() : wired==RTL? rtl_link() : 0, w= l? 0 : wifi_link();
  kind= w? WIFI : wired; return w? w : l;
}
void e1000_log_state(void);
void nic_log_state(void){ if(wired==RTL) rtl_log_state(); else if(wired==E1000) e1000_log_state(); }

/* A very small vulkan-1.dll: hands every question for a Vulkan function to one driver, vulkan_lvp.dll (Mesa's Lavapipe, Vulkan on the CPU),
   which lies beside it. The real vulkan-1.dll looks drivers up in the registry and can use several; programs that ask it for all functions by
   name (Rust's ash and wgpu, SDL, volk) do not notice the difference. Programs linked against other vk... names need the real one.
     x86_64-w64-mingw32-gcc -O2 -shared -static-libgcc -s -o vulkan-1.dll tools/dev/vulkan1.c */
#include <windows.h>
#include <string.h>
typedef void (*fn)(void);
typedef fn (WINAPI *gipa)(void *, const char *);
typedef int (WINAPI *negotiate)(unsigned *);

static gipa driver(void){
  static gipa volatile found; if(found) return found;
  HMODULE m = LoadLibraryA("vulkan_lvp.dll"); if(!m) return 0;
  SetEnvironmentVariableA("PHOTOCRAFT_CPU_CANVAS", "1");
  negotiate n = (negotiate)(void *)GetProcAddress(m, "vk_icdNegotiateLoaderICDInterfaceVersion");
  unsigned v = 5; if(n) n(&v);              /* from version 3 on the driver makes the surfaces of windows itself */
  return found = (gipa)(void *)GetProcAddress(m, "vk_icdGetInstanceProcAddr");
}
/* Layers are the real vulkan-1.dll's own business, drivers do not know the question: there are none */
static int WINAPI no_layers(unsigned *count, void *list){ (void)list; *count = 0; return 0; }
static int WINAPI no_device_layers(void *gpu, unsigned *count, void *list){ (void)gpu; (void)list; *count = 0; return 0; }

/* Lavapipe says that it is a CPU. PhotoCraft (0.25) then warns at every start, and the button it suggests ("Keep Using CPU") is saved and makes
   it insist on Direct3D 12 from then on, which Willows does not have: it did not start again. So the driver is called an integrated graphics
   chip here. VkPhysicalDeviceProperties has the type at byte 16; in the ...2 structure the same comes after a 16-byte header.
   PhotoCraft would then also put the picture together with the "graphics chip", which is half as fast here as its own code for processors;
   PHOTOCRAFT_CPU_CANVAS, a switch of its own, keeps it from that. */
typedef void (WINAPI *props)(void *gpu, void *out);
static props real_props, real_props2;
static void as_gpu(int *type){ if(*type == 4) *type = 1; }
static void WINAPI get_props(void *gpu, void *out){ real_props(gpu, out); as_gpu((int *)((char *)out + 16)); }
static void WINAPI get_props2(void *gpu, void *out){ real_props2(gpu, out); as_gpu((int *)((char *)out + 32)); }

static void *last_instance;                /* the driver names vkGetDeviceProcAddr only for an instance */
__declspec(dllexport) fn WINAPI vkGetInstanceProcAddr(void *instance, const char *name){
  if(!strcmp(name, "vkGetInstanceProcAddr")) return (fn)vkGetInstanceProcAddr;
  if(!strcmp(name, "vkEnumerateInstanceLayerProperties")) return (fn)no_layers;
  if(!strcmp(name, "vkEnumerateDeviceLayerProperties")) return (fn)no_device_layers;
  if(instance) last_instance = instance;
  gipa g = driver(); fn f = g ? g(instance, name) : 0;
  if(f && !strcmp(name, "vkGetPhysicalDeviceProperties")){ real_props = (props)(void *)f; return (fn)get_props; }
  if(f && (!strcmp(name, "vkGetPhysicalDeviceProperties2") || !strcmp(name, "vkGetPhysicalDeviceProperties2KHR"))){ real_props2 = (props)(void *)f; return (fn)get_props2; }
  return f;
}
__declspec(dllexport) fn WINAPI vkGetDeviceProcAddr(void *device, const char *name){
  gipa g = driver(); gipa d = g ? (gipa)(void *)g(last_instance, "vkGetDeviceProcAddr") : 0; return d ? d(device, name) : 0;
}

#include <stddef.h>
#include <stdint.h>

#define GS_WEAK __attribute__((weak))

GS_WEAK void *MTLCreateSystemDefaultDevice(void) { return NULL; }
GS_WEAK void *objc_getClass(const char *name) { (void)name; return NULL; }
GS_WEAK void *sel_registerName(const char *name) { (void)name; return NULL; }
GS_WEAK void *objc_autoreleasePoolPush(void) { return NULL; }
GS_WEAK void objc_autoreleasePoolPop(void *pool) { (void)pool; }
GS_WEAK void *objc_msgSend(void *obj, void *sel, ...) { (void)obj; (void)sel; return NULL; }

GS_WEAK void *CGColorSpaceCreateDeviceRGB(void) { return NULL; }
GS_WEAK void CGColorSpaceRelease(void *cs) { (void)cs; }
GS_WEAK void *CGDataProviderCreateWithData(void *info, const void *data, int64_t size, void *cb) {
    (void)info; (void)data; (void)size; (void)cb; return NULL;
}
GS_WEAK void CGDataProviderRelease(void *p) { (void)p; }
GS_WEAK void *CGImageCreate(int64_t w, int64_t h, int64_t bpc, int64_t bpp, int64_t bpr,
                            void *cs, int info, void *prov, void *dec, int interp, int intent) {
    (void)w; (void)h; (void)bpc; (void)bpp; (void)bpr;
    (void)cs; (void)info; (void)prov; (void)dec; (void)interp; (void)intent;
    return NULL;
}
GS_WEAK void CGImageRelease(void *img) { (void)img; }

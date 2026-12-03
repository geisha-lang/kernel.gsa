#include <stddef.h>
#include <stdint.h>

#define SDR_WEAK __attribute__((weak))

SDR_WEAK void *MTLCreateSystemDefaultDevice(void) { return NULL; }
SDR_WEAK void *objc_getClass(const char *name) { (void)name; return NULL; }
SDR_WEAK void *sel_registerName(const char *name) { (void)name; return NULL; }
SDR_WEAK void *objc_autoreleasePoolPush(void) { return NULL; }
SDR_WEAK void objc_autoreleasePoolPop(void *pool) { (void)pool; }
SDR_WEAK void *objc_msgSend(void *obj, void *sel, ...) { (void)obj; (void)sel; return NULL; }

SDR_WEAK void *CGColorSpaceCreateDeviceRGB(void) { return NULL; }
SDR_WEAK void CGColorSpaceRelease(void *cs) { (void)cs; }
SDR_WEAK void *CGDataProviderCreateWithData(void *info, const void *data, int64_t size, void *cb) {
    (void)info; (void)data; (void)size; (void)cb; return NULL;
}
SDR_WEAK void CGDataProviderRelease(void *p) { (void)p; }
SDR_WEAK void *CGImageCreate(int64_t w, int64_t h, int64_t bpc, int64_t bpp, int64_t bpr,
                            void *cs, int info, void *prov, void *dec, int interp, int intent) {
    (void)w; (void)h; (void)bpc; (void)bpp; (void)bpr;
    (void)cs; (void)info; (void)prov; (void)dec; (void)interp; (void)intent;
    return NULL;
}
SDR_WEAK void CGImageRelease(void *img) { (void)img; }

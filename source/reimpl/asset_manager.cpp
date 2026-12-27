#include "reimpl/asset_manager.h"
#include "utils/logger.h"

#include <pthread.h>
#include <new>
#include <climits>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <libc_bridge/libc_bridge.h>
#include <string>

typedef struct assetManager {
    int dummy = 0; // TODO: mb we will need to store something here in future
    pthread_mutex_t mLock;
} assetManager;

// The handle belongs to one stdio implementation for its entire lifetime.
#ifdef USE_SCELIBC_IO
#define ASSET_IO(name) sceLibcBridge_##name
#else
#define ASSET_IO(name) name
#endif

struct AAsset {
    FILE *stream;
    long length;
};

static AAssetManager * g_AAssetManager = nullptr;

AAssetManager * AAssetManager_create() {
    if (g_AAssetManager) return g_AAssetManager;

    assetManager am;

    pthread_mutex_init(&am.mLock, nullptr);

    g_AAssetManager = (AAssetManager *) malloc(sizeof(assetManager));
    memcpy(g_AAssetManager, &am, sizeof(assetManager));

    return g_AAssetManager;
}

AAsset* AAssetManager_open(AAssetManager* mgr, const char* filename, int mode) {
    if (!filename) return nullptr;
    std::string path = std::string(DATA_PATH "assets/") + filename;
    FILE *stream = ASSET_IO(fopen)(path.c_str(), "rb");
    if (!stream) return nullptr;
    long length = ASSET_IO(fseek)(stream, 0, SEEK_END) ? -1 : ASSET_IO(ftell)(stream);
    if (length >= 0 && !ASSET_IO(fseek)(stream, 0, SEEK_SET)) {
        AAsset *asset = new (std::nothrow) AAsset{stream, length};
        if (asset) return asset;
    }
    ASSET_IO(fclose)(stream);
    return nullptr;
}

void AAsset_close(AAsset* asset) {
    if (!asset) return;
    ASSET_IO(fclose)(asset->stream);
    delete asset;
}

int AAsset_read(AAsset* asset, void* buf, size_t count) {
    if (!asset || (!buf && count)) return -1;
    if (!count) return 0;
    size_t n = ASSET_IO(fread)(buf, 1, count > INT_MAX ? INT_MAX : count, asset->stream);
    return !n && ASSET_IO(ferror)(asset->stream) ? -1 : (int)n;
}

off_t AAsset_seek(AAsset* asset, off_t offset, int whence) {
    if (!asset || offset < LONG_MIN || offset > LONG_MAX ||
        ASSET_IO(fseek)(asset->stream, (long)offset, whence)) return -1;
    return ASSET_IO(ftell)(asset->stream);
}

off_t AAsset_getRemainingLength(AAsset* asset) {
    if (!asset) return -1;
    long at = ASSET_IO(ftell)(asset->stream);
    if (at < 0) return -1;
    return at < asset->length ? asset->length - at : 0;
}

off_t AAsset_getLength(AAsset* asset) {
    return asset ? asset->length : -1;
}

AAssetDir* AAssetManager_openDir(AAssetManager* mgr, const char* dirName) {
    l_error("AAssetManager_openDir: %s", dirName);
    return (AAssetDir *)strdup("dummy");
}

void AAssetDir_close(AAssetDir* assetDir) {
    l_error("AAssetDir_close");
    free(assetDir);
}

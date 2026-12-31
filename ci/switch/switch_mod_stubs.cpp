// 汉化版：关闭原生模组加载器（ALEKS2_NATIVE_MOD_LOADER=OFF）时用。
// platforms/switch/source/switch_startup.cpp 和 src/dusk/main.cpp 里无条件引用了
// 加载器里的这几个符号，这里给空实现：没有模组，也就没有模组线程、socket、映射
// 和 hook 区需要释放。
#include <cstddef>
#include <cstdint>

extern "C" {

int aleks2_live_mod_threads(void) { return 0; }

size_t aleks2_close_mod_sockets(void) { return 0; }

int aleks2_release_mod_images(int* released, uint32_t* last_rc) {
    if (released != nullptr) {
        *released = 0;
    }
    if (last_rc != nullptr) {
        *last_rc = 0;
    }
    return 0;
}

int aleks2_release_hook_arenas(uint32_t* released, uint32_t* last_rc) {
    if (released != nullptr) {
        *released = 0;
    }
    if (last_rc != nullptr) {
        *last_rc = 0;
    }
    return 0;
}

}  // extern "C"

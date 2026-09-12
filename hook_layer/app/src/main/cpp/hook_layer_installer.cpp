#include <jni.h>
#include "hook_layer/types.h"
#include "hook_layer/base_library.h"

int (*real_fib)(int);
int our_fibonacci(int n) {
    auto result = real_fib(n);
    return result * 5;
}

JNIEXPORT jint JNI_OnLoad(JavaVM* vm, void* reserved) {
    hook_layer::Hook hook_installer_pool(100);

    BaseLibrary native_fib_lib("com.tests.hooklayer", "fib_native", true);
    if (native_fib_lib) {
        auto target_fib_addr = native_fib_lib.locate_addr_of("fibonacci@@Base");
        hook_installer_pool.install_hook_type(target_fib_addr, our_fibonacci, &real_fib);
        hook_installer_pool.remove_hook(target_fib_addr);
    }
    return JNI_VERSION_1_6;
}
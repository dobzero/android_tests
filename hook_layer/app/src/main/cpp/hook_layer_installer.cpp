#include <thread>
#include <jni.h>


#include "hook_layer/types.h"
#include "hook_layer/base_library.h"

int (*real_fib)(int);
int our_fibonacci(int n) {
    auto result = real_fib(n);
    return result * 5;
}

std::optional<hook_layer::Hook> hook_installer_pool;
void * target_fib_addr=nullptr;
void * target_trouble= nullptr;

void * remove_all_hooks(void *_) {
    using namespace std::chrono_literals;
    std::this_thread::sleep_for(10s);
    hook_installer_pool->remove_hook(target_fib_addr);
    return nullptr;
}


void (*real_trouble)();
void our_trouble() {
    real_trouble();
}


JNIEXPORT jint JNI_OnLoad(JavaVM* vm, void *unused) {
    hook_installer_pool.emplace(12);

    BaseLibrary native_fib_lib("fib_native", false);
    if (native_fib_lib) {
        target_fib_addr = native_fib_lib.locate_addr_of("fibonacci");
        hook_installer_pool->install_hook_type(target_fib_addr, our_fibonacci, &real_fib);

        target_trouble = native_fib_lib.locate_addr_of("trouble");
        hook_installer_pool->install_hook_type(target_trouble, our_trouble, &real_trouble);
    }
    pthread_t thread;
    pthread_create(&thread, nullptr, remove_all_hooks, nullptr);
    return JNI_VERSION_1_6;

}
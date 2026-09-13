#include <thread>
#include <jni.h>


#include "hook_layer/types.h"
#include "hook_layer/base_library.h"

int (*real_fib)(int);
int our_fibonacci(int n) {
    auto result = real_fib(n);
    return result * 5;
}

std::unique_ptr<hook_layer::Hook> hook_installer_pool;
void * target_fib_addr=nullptr;

void * remove_all_hooks(void *_) {
    using namespace std::chrono_literals;
    std::this_thread::sleep_for(100s);
    hook_installer_pool->remove_hook(target_fib_addr);
    return nullptr;
}

extern "C"
JNIEXPORT void JNICALL
Java_com_tests_hooklayer_MainActivity_onCreateMainActivity(JNIEnv *env, jobject _, jobject context) {
    hook_installer_pool = std::make_unique<hook_layer::Hook>(100);

    BaseLibrary native_fib_lib("fib_native", false);
    if (native_fib_lib) {
        target_fib_addr = native_fib_lib.locate_addr_of("fibonacci");
        hook_installer_pool->install_hook_type(target_fib_addr, our_fibonacci, &real_fib);
    }
    pthread_t thread;
    pthread_create(&thread, nullptr, remove_all_hooks, nullptr);

}
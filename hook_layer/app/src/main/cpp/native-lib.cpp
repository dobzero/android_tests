#include <jni.h>
#include <string>
#include <format>

extern "C" int fibonacci(int n) {
    int i =0, j = 1;
    int r=0;
    for (size_t c=0;c<n;c++) {
        r = i + j;
        j = i;
        i = r;
    }
    return r;
}
extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM
* vm,
void *unused
) {
    auto fib_addr = reinterpret_cast<uintptr_t>(fibonacci);
    return fib_addr ? JNI_VERSION_1_6 : JNI_ERR;
}

extern "C" void trouble();

extern "C" JNIEXPORT jstring JNICALL
Java_com_tests_hooklayer_MainActivity_stringFromJNI(JNIEnv* env, jobject) {
    size_t j=0;
    for (size_t i=0; i<100; i++) {
        j++;
    }
    void (*trouble_addr)() = trouble;
    trouble_addr();

    const auto result = std::format("fibonacci value: {}", fibonacci(10));
    return env->NewStringUTF(result.c_str());
}
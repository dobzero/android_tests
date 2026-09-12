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

extern "C" JNIEXPORT jstring JNICALL
Java_com_tests_hooklayer_MainActivity_stringFromJNI(JNIEnv* env, jobject) {
    const auto result = std::format("fibonacci value: {}", fibonacci(10));
    return env->NewStringUTF(result.c_str());
}
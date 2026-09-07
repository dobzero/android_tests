#include <jni.h>
#include "hook_layer/types.h"

JNIEXPORT jint JNI_OnLoad(JavaVM* vm, void* reserved) {
    hook_layer::Hook hooks_installer(100);
    return JNI_VERSION_1_6;
}
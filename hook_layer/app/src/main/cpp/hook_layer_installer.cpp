#include <jni.h>
#include "hook_layer/types.h"

JNIEXPORT jint JNI_OnLoad(JavaVM* vm, void* reserved) {
    hook_layer::Hook hooks_installer(100);

    hooks_installer.install_hook();
    hooks_installer.remove_hook();

    return JNI_VERSION_1_6;
}
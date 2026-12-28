#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include "../../pal_jni.c"

static JNIEnv testEnv;
static bool missingHelper, pendingException, validLoader = true;
static int helperLoads, registrations, globalRefs, globalDeletes;
static bool legacy;
static int legacyHelperLoads;
static char requestedClass[128];
static jobject loader = (jobject)(uintptr_t)0x123;
static jint get_env(JavaVM* vm, void** env, jint version)
{
    assert(version == JNI_VERSION_1_6);
    *env = &testEnv;
    return JNI_OK;
}
static jclass find_class(JNIEnv* env, const char* name)
{
    if (strncmp(name, "net/dot/android/crypto/", 23) == 0)
    {
        assert(legacy);
        ++legacyHelperLoads;
    }
    return (jclass)(uintptr_t)1;
}
static jboolean is_instance(JNIEnv* env, jobject object, jclass klass) { return validLoader; }
static jobject global_ref(JNIEnv* env, jobject object) { ++globalRefs; return object; }
static void delete_global(JNIEnv* env, jobject object) { ++globalDeletes; }
static void delete_local(JNIEnv* env, jobject object) {}
static jmethodID method(JNIEnv* env, jclass klass, const char* name, const char* signature) { return (jmethodID)(uintptr_t)2; }
static jfieldID field(JNIEnv* env, jclass klass, const char* name, const char* signature) { return (jfieldID)(uintptr_t)3; }
static jstring new_string(JNIEnv* env, const char* value)
{
    snprintf(requestedClass, sizeof(requestedClass), "%s", value);
    return (jstring)(uintptr_t)4;
}
static jobject call_object(JNIEnv* env, jobject object, jmethodID id, ...)
{
    assert(object == loader);
    assert(strncmp(requestedClass, "net.dot.android.crypto.", 23) == 0);
    assert(strchr(requestedClass, '/') == NULL);
    ++helperLoads;
    if (missingHelper) { pendingException = true; return NULL; }
    return (jobject)(uintptr_t)5;
}
static jboolean exception_check(JNIEnv* env) { return pendingException; }
static jint register_natives(JNIEnv* env, jclass klass, const JNINativeMethod* methods, jint count)
{
    assert(count == 1 && strcmp(methods[0].name, "verifyRemoteCertificate") == 0);
    ++registrations;
    return JNI_OK;
}
JNIEXPORT jboolean JNICALL Java_net_dot_android_crypto_DotnetProxyTrustManager_verifyRemoteCertificate(
    JNIEnv* env, jobject object, jlong handle, jstring error) { return JNI_FALSE; }

int main(int argc, char** argv)
{
    struct JNINativeInterface table = {0};
    table.FindClass = find_class;
    table.IsInstanceOf = is_instance;
    table.NewGlobalRef = global_ref;
    table.DeleteGlobalRef = delete_global;
    table.DeleteLocalRef = delete_local;
    table.GetMethodID = method;
    table.GetStaticMethodID = method;
    table.GetFieldID = field;
    table.GetStaticFieldID = field;
    table.NewStringUTF = new_string;
    table.CallObjectMethod = call_object;
    table.ExceptionCheck = exception_check;
    table.RegisterNatives = register_natives;
    testEnv = &table;
    struct JNIInvokeInterface vmTable = {0};
    vmTable.GetEnv = get_env;
    JavaVM vm = &vmTable;
    if (argc == 2 && strcmp(argv[1], "--legacy") == 0)
    {
        legacy = true;
        assert(AndroidCryptoNative_InitLibraryOnLoad(&vm, NULL) == JNI_VERSION_1_6);
        assert(g_hostClassLoader == NULL && legacyHelperLoads == 3 && registrations == 1);
        puts("PASS traditional JNI_OnLoad retains application helper lookup");
        return 0;
    }
    assert(AndroidCryptoNative_InitWithClassLoader(NULL, loader) == JNI_ERR);
    assert(AndroidCryptoNative_InitWithClassLoader(&vm, NULL) == JNI_ERR);
    validLoader = false;
    assert(AndroidCryptoNative_InitWithClassLoader(&vm, loader) == JNI_ERR);
    validLoader = true;
    missingHelper = true;
    assert(AndroidCryptoNative_InitWithClassLoader(&vm, loader) == JNI_ERR);
    assert(gJvm == NULL && g_hostClassLoader == NULL && pendingException);
    assert(globalRefs == 1 && globalDeletes == 1 && registrations == 0);
    pendingException = missingHelper = false;
    helperLoads = 0;
    assert(AndroidCryptoNative_InitWithClassLoader(&vm, loader) == JNI_VERSION_1_6);
    assert(gJvm == &vm && g_hostClassLoader == loader && helperLoads == 6 && registrations == 1);
    assert(AndroidCryptoNative_InitWithClassLoader(&vm, loader) == JNI_ERR);
    assert(registrations == 1);
    assert(AndroidCryptoNative_InitLibraryOnLoad(&vm, NULL) == JNI_ERR);
    puts("PASS explicit crypto host initialization, private helper lookup, failure cleanup and reinitialization rejection");
}

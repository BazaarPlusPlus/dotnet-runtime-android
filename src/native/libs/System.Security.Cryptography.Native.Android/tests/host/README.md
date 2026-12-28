# Android crypto host regression

Run `test.sh` under Linux/WSL with `ANDROID_NDK_ROOT` pointing to an NDK with
`jni.h`. Set `CC=clang-18` when the default C compiler is unavailable. Temporary
outputs are removed after execution; the runtime's artifacts link is untouched.

The test compiles the real `pal_jni.c` with a fake JNI table. It checks that
explicit host initialization resolves helper classes through the supplied
ClassLoader, retains platform FindClass behavior, registers the trust callback,
cleans up a missing-helper failure, rejects repeated initialization and preserves
traditional JNI_OnLoad initialization. The test ClassLoader and VM are fixtures;
it does not prove ART loading or TLS behavior.

`AndroidCryptoNative_InitWithClassLoader(JavaVM*, jobject)` is a shared-library
hosting extension. A host calls it once on an attached thread, with no pending
JNI exception, before using crypto APIs. The host serializes startup. The native
library retains the loader for process lifetime and uses it only for its private
`net.dot.android.crypto` helpers. It must be the same module used for managed
P/Invoke. Hosts must not combine Java System.load and namespace-local dlopen
copies, or reinitialize a module already initialized through JNI_OnLoad.

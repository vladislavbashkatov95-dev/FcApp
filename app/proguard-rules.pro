# Защита GameActivity от уничтожения и обфускации оптимизатором R8
-keep class com.google.android.games.packagestubs.** { *; }
-keep class com.google.android.games.activity.** { *; }

# Защита ваших кастомных JNI методов, которые связывают Си-пайплайн с Android
-keepclasseswithmembernames class * {
    native <methods>;
}

# Защита сигнатур классов JNI коллбэков жизненного цикла
-keepclassmembers class * extends com.google.android.games.activity.GameActivity {
    *** onCreate(...);
    *** onDestroy(...);
}
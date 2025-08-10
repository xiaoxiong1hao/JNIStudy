package com.example.jnitest;

public class MathTest {
    static {
        System.loadLibrary("math_library");
    }

    public static native int add (int a, int b);
}

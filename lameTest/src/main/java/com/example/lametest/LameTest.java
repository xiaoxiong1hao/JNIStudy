package com.example.lametest;

public class LameTest {
    static {
        System.loadLibrary("lamelibrarytest");
    }

    public static native String lameVersion ();
    public static native int init(String pcmPath, int audioChannels, int bitRate,
                           int sampleRate, String mp3Path);
    public static native void encode();
    public static native void destroy();
}

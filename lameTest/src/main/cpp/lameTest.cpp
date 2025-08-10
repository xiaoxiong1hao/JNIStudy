//
// Created by 远山澜 on 2025/7/13.
//
#define Mp3Encoder encoder

#include <jni.h>
#include <cstring>
#include <string>
#include "lameTest.h"
#include "lame/lame.h"
#define TAG "david2"

#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, TAG, __VA_ARGS__)

extern "C" JNIEXPORT jstring JNICALL Java_com_example_lametest_LameTest_lameVersion
(JNIEnv * env, jclass lameTestClass) {
    jstring hello = env ->NewStringUTF("hello from david ");
    const char * c_str = env->GetStringUTFChars(hello, nullptr);
    size_t len = strlen(c_str) + strlen(get_lame_version());
    std::string result;
    result.reserve(len + 1);
    result.append(c_str);
    result.append(get_lame_version());
    env ->ReleaseStringUTFChars(hello,c_str);
    return env ->NewStringUTF(result.c_str());
}

/*
 * Class:     com_example_lametest_LameTest
 * Method:    init
 * Signature: (Ljava/lang/String;IIILjava/lang/String;)I
 */
extern "C" JNIEXPORT jint JNICALL Java_com_example_lametest_LameTest_init
        (JNIEnv * env, jclass lameTest, jstring pcmFilePath,
         jint audioChannels, jint bitRate, jint sampleRate,
         jstring mp3FilePath) {
    LOGD("init start++++++");
    const char * pcmPath = env->GetStringUTFChars(pcmFilePath, NULL);
    LOGD("pcmPath: %s", pcmPath);
    const char * mp3Path = env->GetStringUTFChars(mp3FilePath, NULL);
    LOGD("pcmPath: %s", mp3Path);
    LOGD("encoder is null: %d", encoder.isValid());
    jint result = encoder.Init(pcmPath, mp3Path, sampleRate,
                  audioChannels, bitRate);
    env->ReleaseStringUTFChars(pcmFilePath, pcmPath);
    env->ReleaseStringUTFChars(mp3FilePath,mp3Path);
    LOGD("init end------");
    return result;
}

/*
 * Class:     com_example_lametest_LameTest
 * Method:    encode
 * Signature: ()V
 */
extern "C" JNIEXPORT void JNICALL Java_com_example_lametest_LameTest_encode
(JNIEnv * env, jclass lameTest){
    encoder.Encode();
}

/*
 * Class:     com_example_lametest_LameTest
 * Method:    destroy
 * Signature: ()V
 */
extern "C" JNIEXPORT void JNICALL Java_com_example_lametest_LameTest_destroy
(JNIEnv * env, jclass lameTest){
    encoder.Destory();
}

int Mp3Encoder::Init(const char * pcmFilePath, const char * mp3FilePath,
                     int sampleRate, int channels, int bitRate) {
    int ret = -1;
    LOGD("pcm file open start+++++++++");
    pcmFile = fopen(pcmFilePath, "rb");
    LOGD("pcm file open end-----------");
    if (pcmFile) {
        LOGD("mp3 file open start+++++++++");
        mp3File = fopen(mp3FilePath, "wb");
        LOGD("mp3 file open end-----------");
        if (mp3File) {
            lameClient = lame_init();
            lame_set_in_samplerate(lameClient, sampleRate);
            lame_set_out_samplerate(lameClient, sampleRate);
            lame_set_num_channels(lameClient, channels);
            lame_set_brate(lameClient, bitRate / 1000);
            lame_init_params(lameClient);
            ret = 0;
        }
    }
    return ret;
}

void Mp3Encoder::Encode() {
    int bufferSize = 1024 * 256;
    short * buffer = new short[bufferSize / 2];
    short * leftBuffer = new short[bufferSize / 4];
    short * rightBuffer = new short[bufferSize / 4];
    unsigned char * mp3_buffer = new unsigned char [bufferSize];
    size_t readBufferSize = 0;

    //读取一段bufferSize大小的PCM数据buffer
    while ((readBufferSize = fread(buffer, 2, bufferSize / 2,
                                   pcmFile)) > 0) {
        //编码前将buffer的左右声道拆分开
        for (int i = 0; i < readBufferSize; i++) {
            if (i % 2 == 0) {
                leftBuffer[i / 2] = buffer[i];
            } else {
                rightBuffer[i / 2] = buffer[i];
            }
        }
        //送入到LAME编码器
        size_t wroteSize = lame_encode_buffer(lameClient, leftBuffer,
                                              rightBuffer, readBufferSize / 2,
                                              mp3_buffer, bufferSize);
        //将编码之后的数据mp3_buffer写入到MP3文件中
        fwrite(mp3_buffer, 1, wroteSize, mp3File);
    }
    delete[] buffer;
    delete[] leftBuffer;
    delete[] rightBuffer;
    delete[] mp3_buffer;
}

void Mp3Encoder::Destory() {
    if (pcmFile) {
        fclose(pcmFile);
    }
    if (mp3File) {
        fclose(mp3File);
        lame_close(lameClient);
    }
}
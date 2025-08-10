//
// Created by 远山澜 on 2025/7/13.
//

#ifndef JNITEST_LAMETEST_H
#define JNITEST_LAMETEST_H


#include <android/log.h>
#include "lame/lame.h"

class lameTest{

};

class Mp3Encoder {
    private:
        FILE* pcmFile;
        FILE* mp3File;
        lame_t lameClient;
        int * data = nullptr;
    public:
        Mp3Encoder() { __android_log_print(ANDROID_LOG_DEBUG, "david2", "Mp3Encoder initiated!"); }
        ~Mp3Encoder() {}
        bool isValid() const {
            /* 自定义有效性检查逻辑 */
            return data != nullptr;
        }
        int Init(const char * pcmFilePath, const char * mp3FilePath,
                 int sampleRate, int channels, int bitRate);
        void Encode();
        void Destory();
};

Mp3Encoder encoder;


#endif //JNITEST_LAMETEST_H

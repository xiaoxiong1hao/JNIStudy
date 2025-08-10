package com.example.jnitest;

import android.app.Activity;
import android.media.MediaMuxer;
import android.os.Bundle;
import android.util.Log;

import androidx.annotation.LongDef;
import androidx.annotation.Nullable;

import com.example.lametest.LameTest;

import java.io.File;

public class JNITestActivity extends Activity {
    public static final String TAG = "david2";

    @Override
    protected void onCreate(@Nullable Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.jnitest);
        Log.d("david2", "onCreate: ");
        //Log.d("david2",String.valueOf(MathTest.add(1,2)));
        Log.d("david2", LameTest.lameVersion());

        Log.d(TAG, "onCreate getBaseContext: " + getBaseContext().getFilesDir().getAbsolutePath());
        Log.d(TAG, "onCreate output.pcm is Exist: " + (new File(getBaseContext().getFilesDir().getAbsolutePath() + "/output.pcm")).exists());

        Log.d("david2", "LameTest.init(): " + LameTest.init(getBaseContext().getFilesDir().getAbsolutePath() + "/output.pcm",
                1,192000,16000,
                getBaseContext().getFilesDir().getAbsolutePath() + "/output.mp3"));

    }

    @Override
    protected void onResume() {
        super.onResume();

        Log.d(TAG, "encode start++++++++++");
        LameTest.encode();
        Log.d(TAG, "encode end----------");

        LameTest.destroy();
        Log.d(TAG, "lameClient destroyed.");



    }
}

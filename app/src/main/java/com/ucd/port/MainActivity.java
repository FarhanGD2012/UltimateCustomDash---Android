package com.ucd.port;

import android.view.View;
import org.cocos2dx.lib.Cocos2dxActivity;

public class MainActivity extends Cocos2dxActivity {
    static { System.loadLibrary("ucd"); }

    @Override public void onWindowFocusChanged(boolean focus) {
        super.onWindowFocusChanged(focus);
        if (focus) getWindow().getDecorView().setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY | View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION);
    }
}

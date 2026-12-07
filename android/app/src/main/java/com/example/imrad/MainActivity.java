package com.example.imrad;

import android.app.NativeActivity;
import android.content.ActivityNotFoundException;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ActivityInfo;
import android.content.pm.PackageManager;
import android.content.res.Configuration;
import android.graphics.Insets;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.text.Editable;
import android.text.InputType;
import android.text.TextWatcher;
import android.view.KeyEvent;
import android.view.View;
import android.view.ViewGroup;
import android.view.WindowInsets;
import android.view.inputmethod.EditorInfo;
import android.view.inputmethod.InputMethodManager;
import android.widget.EditText;
import android.widget.FrameLayout;
import android.widget.Toast;

/**
 * Hosts the native ImRAD editor.
 *
 * Responsibilities:
 *  - load libimrad.so and let NativeActivity create the surface;
 *  - provide a hidden EditText for the soft keyboard and forward typed
 *    characters to the editor (ImGui needs the text, not key codes);
 *  - report display insets (status bar / nav bar / keyboard) and rotation;
 *  - forward the back gesture to the native side.
 *
 * The layout is edge-to-edge on every supported version (Android 12..16). The
 * editor handles the insets itself through ImRad::GetUserData(), so the native
 * surface stays full screen and no inset padding is applied here.
 */
public class MainActivity extends NativeActivity
        implements TextWatcher, android.widget.TextView.OnEditorActionListener {

    private EditText mEditText;
    private View mView;

    // Native hooks (implemented in src/app/main_android.cpp)
    private native void OnGlobalLayout(int statusBarHeight, int navBarHeight, int kbdHeight);
    private native void OnScreenRotation(int deg);
    private native void OnInputCharacter(int ch);
    private native void OnSpecialKey(int code);
    private native void OnBackPressed();

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        // Load the native library named in the manifest meta-data.
        try {
            ActivityInfo ai = getPackageManager().getActivityInfo(
                    getIntent().getComponent(), PackageManager.GET_META_DATA);
            if (ai.metaData != null) {
                String ln = ai.metaData.getString("android.app.lib_name");
                if (ln != null)
                    System.loadLibrary(ln);
            }
        } catch (PackageManager.NameNotFoundException e) {
            // NativeActivity loads the library itself; nothing to do.
        }

        // Full screen without the system bars stealing space from the surface.
        applyEdgeToEdge();

        // A 1x1 hidden EditText receives the soft keyboard input.
        FrameLayout layout = new FrameLayout(this);
        setContentView(layout, new FrameLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));

        mEditText = new EditText(this);
        mEditText.setOnEditorActionListener(this);
        mEditText.addTextChangedListener(this);
        mEditText.setLayoutParams(new FrameLayout.LayoutParams(1, 1));
        layout.addView(mEditText);

        // The real surface is created by NativeActivity below this view.
        mView = new View(this);
        mView.setLayoutParams(new FrameLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        layout.addView(mView);

        // Watch layout changes to compute the soft keyboard height.
        View root = getWindow().getDecorView().findViewById(android.R.id.content);
        root.getViewTreeObserver().addOnGlobalLayoutListener(this::reportInsets);
    }

    private void applyEdgeToEdge() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
            getWindow().setDecorFitsSystemWindows(false);
        } else {
            // Android 11 and older (minSdk 26 keeps this reachable)
            getWindow().getDecorView().setSystemUiVisibility(
                    View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                            | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                            | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION);
        }
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
            getWindow().getAttributes().layoutInDisplayCutoutMode =
                    android.view.WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
        }
    }

    private void reportInsets() {
        View decor = getWindow().getDecorView();
        int screenHeight = decor.getRootView().getHeight();

        int statusBar = 0;
        int navBar = 0;
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
            WindowInsets wi = decor.getRootWindowInsets();
            if (wi != null) {
                Insets bars = wi.getInsets(WindowInsets.Type.systemBars());
                statusBar = bars.top;
                navBar = bars.bottom;
                if (getResources().getConfiguration().orientation == Configuration.ORIENTATION_LANDSCAPE) {
                    navBar = Math.max(bars.bottom, bars.left + bars.right);
                }
            }
        } else {
            int dpi = getResources().getConfiguration().densityDpi;
            statusBar = 24 * dpi / 160;
            navBar = 48 * dpi / 160;
        }

        int visibleBottom = 0;
        android.graphics.Rect r = new android.graphics.Rect();
        decor.getWindowVisibleDisplayFrame(r);
        visibleBottom = Math.max(0, screenHeight - r.bottom);
        int kbdHeight = Math.max(0, visibleBottom - navBar);

        OnGlobalLayout(statusBar, navBar, kbdHeight);
        OnScreenRotation(getRotation());
    }

    @Override
    public void onConfigurationChanged(Configuration newConfig) {
        super.onConfigurationChanged(newConfig);
        OnScreenRotation(getRotation());
        reportInsets();
    }

    /** 0, 90, 180 or 270 degrees, matching ImRad's screen-space handling. */
    public int getRotation() {
        switch (getWindowManager().getDefaultDisplay().getRotation()) {
            case android.view.Surface.ROTATION_90: return 90;
            case android.view.Surface.ROTATION_180: return 180;
            case android.view.Surface.ROTATION_270: return 270;
            default: return 0;
        }
    }

    /** Logical density in dpi, used for ImRad's device independent pixels. */
    public int getDpi() {
        return getResources().getConfiguration().densityDpi;
    }

    // --- Soft keyboard -------------------------------------------------------

    /** @param type see ImRad::IMEType; high byte is the IME action. */
    public void showSoftInput(final int type) {
        final int[] actionMap = {
                EditorInfo.IME_ACTION_NONE,
                EditorInfo.IME_ACTION_DONE, EditorInfo.IME_ACTION_GO,
                EditorInfo.IME_ACTION_NEXT, EditorInfo.IME_ACTION_PREVIOUS,
                EditorInfo.IME_ACTION_SEARCH, EditorInfo.IME_ACTION_SEND
        };
        runOnUiThread(() -> {
            InputMethodManager mgr =
                    (InputMethodManager) getSystemService(Context.INPUT_METHOD_SERVICE);
            if (mgr == null)
                return;
            mEditText.setText("");
            mEditText.setImeOptions(actionMap[Math.min(actionMap.length - 1, type >> 8)]);
            mEditText.requestFocus();
            switch (type & 0xff) {
                case 0:
                    mgr.hideSoftInputFromWindow(mEditText.getWindowToken(), 0);
                    break;
                case 2: // number
                    mEditText.setInputType(InputType.TYPE_CLASS_NUMBER);
                    mgr.showSoftInput(mEditText, InputMethodManager.SHOW_IMPLICIT);
                    break;
                case 3: // decimal
                    mEditText.setInputType(InputType.TYPE_CLASS_NUMBER | InputType.TYPE_NUMBER_FLAG_DECIMAL);
                    mgr.showSoftInput(mEditText, InputMethodManager.SHOW_IMPLICIT);
                    break;
                default:
                    mEditText.setInputType(InputType.TYPE_CLASS_TEXT
                            | InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS);
                    mgr.showSoftInput(mEditText, InputMethodManager.SHOW_IMPLICIT);
                    break;
            }
        });
    }

    // TextWatcher: forward every typed character to ImGui.
    @Override
    public void afterTextChanged(Editable s) {
        String text = s.toString();
        if (text.isEmpty())
            return;
        for (int i = 0; i < text.length(); i++)
            OnInputCharacter(text.charAt(i));
        s.clear();
    }

    @Override public void beforeTextChanged(CharSequence s, int start, int count, int after) {}
    @Override public void onTextChanged(CharSequence s, int start, int before, int count) {}

    @Override
    public boolean onEditorAction(android.widget.TextView v, int actionId, KeyEvent event) {
        return false;
    }

    // --- Back gesture --------------------------------------------------------

    @Override
    public void onBackPressed() {
        // Kept for Android < 13 and for apps that opted out of predictive back.
        OnBackPressed();
    }

    @Override
    public boolean onKeyDown(int keyCode, KeyEvent event) {
        if (keyCode == KeyEvent.KEYCODE_BACK) {
            OnBackPressed();
            return true;
        }
        return super.onKeyDown(keyCode, event);
    }

    // --- Utilities exposed to the native side --------------------------------

    /** Opens a URL or file with the system handler (used by "check for update"). */
    public void openInShell(String target) {
        runOnUiThread(() -> {
            try {
                Intent intent = new Intent(Intent.ACTION_VIEW, Uri.parse(target));
                startActivity(intent);
            } catch (ActivityNotFoundException e) {
                Toast.makeText(this, "No app to open " + target, Toast.LENGTH_SHORT).show();
            }
        });
    }

    public void performHapticFeedback(int kind) {
        mView.performHapticFeedback(android.view.HapticFeedbackConstants.LONG_PRESS);
    }
}

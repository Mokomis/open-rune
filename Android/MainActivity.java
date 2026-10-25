package org.runeclassic.port;

import org.libsdl.app.SDLActivity;
import android.os.Bundle;
import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.HashSet;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowManager;
import android.view.SurfaceView;
import android.view.SurfaceHolder;
import android.view.Surface;
import android.widget.Button;
import android.widget.RelativeLayout;
import android.widget.TextView;
import java.util.Locale;

public class MainActivity extends SDLActivity {
    private static native void nativeSetEnhanced(boolean enabled);
    private static native int nativeGetVisualMode();
    private static native float nativeGetEngineFps();
    private static native void nativeSetUpscaled(boolean enabled);
    private static native int nativeGetUpscaleMode();
    private static native void nativeSetClarity(int settings);
    private static native int nativeGetClarity();
    private static native void nativeSetWorldFeatures(int settings);
    private static native int nativeGetWorldFeatures();
    private int initialWorldFeatures() {
        return getIntent().hasExtra("worldFeatures") ? getIntent().getIntExtra("worldFeatures",1)
            : getPreferences(MODE_PRIVATE).getInt("worldFeatures",1);
    }
    private void showWorldFeatures() {
        int current=Math.max(0,nativeGetWorldFeatures());
        String[] names={"Environmental sound", "Surface detail", "Surface depth", "Headphone spatial audio"};
        boolean[] checked=new boolean[4];
        for(int i=0;i<4;i++) checked[i]=(current&(1<<i))!=0;
        new android.app.AlertDialog.Builder(this).setTitle("World detail / sound")
            .setMultiChoiceItems(names,checked,(dialog,index,on)-> {
                int value=0; checked[index]=on;
                for(int i=0;i<4;i++) if(checked[i]) value|=1<<i;
                nativeSetWorldFeatures(value);
                getPreferences(MODE_PRIVATE).edit().putInt("worldFeatures",value).apply();
            }).setNeutralButton("Original",(dialog,which)-> {
                nativeSetWorldFeatures(0);
                getPreferences(MODE_PRIVATE).edit().putInt("worldFeatures",0).apply();
            }).setNegativeButton("Close",null).show();
    }
    private static native void nativeNewFight();
    private static native boolean nativeCombatReady();
    private static native void nativeSessionAction(int action);
    private static native int nativeSessionResult();
    private Button campaignButton;
    private Button fightButton;
    private Button upscaleButton;
    private Button clarityButton;
    private int claritySettings;
    private boolean clarityEnabled;
    private int initialClarity() {
        if(getIntent().hasExtra("clarity")) return getIntent().getIntExtra("clarity",13);
        return getPreferences(MODE_PRIVATE).getBoolean("clarityEnabled",true)
            ? getPreferences(MODE_PRIVATE).getInt("claritySettings",13) : 0;
    }
    private void applyClarity() {
        nativeSetClarity(clarityEnabled ? claritySettings : 0);
        getPreferences(MODE_PRIVATE).edit().putBoolean("clarityEnabled",clarityEnabled)
            .putInt("claritySettings",claritySettings).apply();
    }
    private void showClaritySettings() {
        for(int code:new HashSet<>(heldKeys)) key(code,false);
        String[] levels={"Off","Low","Medium"};
        String[] items={"Compare: "+(clarityEnabled ? "Adjusted → Original" : "Original → Adjusted"),
            "Adaptive sharpening: "+levels[Math.min(claritySettings&3,2)],
            "Texture filtering: "+((claritySettings&4)!=0 ? "16×" : "8×"),
            "Shadow / midtone lift: "+levels[Math.min((claritySettings>>3)&3,2)], "World detail / sound"};
        new android.app.AlertDialog.Builder(this).setTitle("Clarity / lighting")
            .setItems(items,(dialog,index)-> {
                if(index==4) { showWorldFeatures(); return; }
                if(index==0) { clarityEnabled=!clarityEnabled; applyClarity(); return; }
                String[] choices=index==2 ? new String[]{"8×","16×"} : levels;
                int selected=index==1 ? claritySettings&3 : index==2 ? ((claritySettings&4)!=0?1:0) : (claritySettings>>3)&3;
                String title=index==1 ? "Sharpening · native resolution" : index==2 ? "Texture filtering" : "Shadow / midtone lift";
                new android.app.AlertDialog.Builder(this).setTitle(title)
                    .setSingleChoiceItems(choices,Math.min(selected,choices.length-1),(choice,value)-> {
                        if(index==1) claritySettings=(claritySettings&~3)|value;
                        else if(index==2) claritySettings=(claritySettings&~4)|(value<<2);
                        else claritySettings=(claritySettings&~24)|(value<<3);
                        clarityEnabled=true;
                        applyClarity();
                        choice.dismiss();
                    }).setNegativeButton("Close",null).show();
            }).setNegativeButton("Close",null).show();
    }
    private boolean requestedUpscale;
    private boolean initialUpscale() {
        return getIntent().hasExtra("upscale") ? getIntent().getBooleanExtra("upscale",false)
            : getPreferences(MODE_PRIVATE).getBoolean("upscale",false);
    }
    private Button visualButton;
    private TextView fpsLabel;
    private long nextBatteryRead;
    private String batteryStatus="";
    private boolean requestedEnhanced;
    private boolean controlsVisible;
    private boolean initialEnhanced() {
        return getIntent().hasExtra("enhanced") ? getIntent().getBooleanExtra("enhanced",false)
            : getPreferences(MODE_PRIVATE).getBoolean("enhanced",false);
    }
    private final Runnable updateVisualStatus=new Runnable() {
        public void run() {
            if(!controlsVisible || visualButton==null) return;
            int mode=nativeGetVisualMode();
            fightButton.setEnabled(nativeCombatReady());
            campaignButton.setEnabled(nativeCombatReady());
            int result=nativeSessionResult();
            String[] messages={"","Game saved","Game loaded","No save exists in this slot","Save unavailable here: leave combat arena or cinematic","Campaign started"};
            if(result>0 && result<messages.length) android.widget.Toast.makeText(MainActivity.this,messages[result],android.widget.Toast.LENGTH_SHORT).show();
            visualButton.setEnabled(mode>=0);
            visualButton.setText(mode<0 ? "Loading…" : mode==1 ? "Bloom/color: Enhanced" : "Bloom/color: Original");
            int clarity=nativeGetClarity();
            clarityButton.setEnabled(clarity>=0);
            clarityButton.setText(clarity<0 ? "Loading…" : clarity==0 ? "Clarity: Original · settings" : "Clarity: Adjusted · settings");
            int upscale=nativeGetUpscaleMode();
            upscaleButton.setEnabled(upscale>=0);
            upscaleButton.setText(upscale<0 ? "Loading…" : upscale==1 ? "Upscaled 75% · tap to compare" : "Native · tap to compare");
            float fps=nativeGetEngineFps();
            long now=android.os.SystemClock.elapsedRealtime();
            if(now>=nextBatteryRead) {
                android.content.Intent battery=registerReceiver(null,new android.content.IntentFilter(android.content.Intent.ACTION_BATTERY_CHANGED));
                if(battery!=null && battery.hasExtra(android.os.BatteryManager.EXTRA_TEMPERATURE))
                    batteryStatus=String.format(Locale.US," · Battery %.1f°C",battery.getIntExtra(android.os.BatteryManager.EXTRA_TEMPERATURE,0)/10.0f);
                nextBatteryRead=now+5000;
            }
            String target=getIntent().getIntExtra("pacing",1)!=0 ? "Target: 120 FPS" : "Pacing off";
            fpsLabel.setText((fps>0 ? String.format(Locale.US,"Engine: %.0f FPS",fps) : "Engine: measuring…")+"\n"+target+batteryStatus);
            visualButton.postDelayed(this,500);
        }
    };
    private final HashSet<Integer> heldKeys=new HashSet<>();
    private int dp(int value) { return Math.round(value*getResources().getDisplayMetrics().density); }
    private void key(int code,boolean down) {
        if(down) { if(heldKeys.add(code)) onNativeKeyDown(code); }
        else if(heldKeys.remove(code)) onNativeKeyUp(code);
    }
    private void button(RelativeLayout overlay,String label,int code,int x,int y,boolean right) {
        Button button=new Button(this);
        button.setText(label);
        button.setTextSize(13);
        button.setAllCaps(false);
        button.setPadding(0,0,0,0);
        button.setAlpha(0.65f);
        RelativeLayout.LayoutParams pos=new RelativeLayout.LayoutParams(dp(64),dp(56));
        pos.addRule(RelativeLayout.ALIGN_PARENT_BOTTOM);
        pos.addRule(right?RelativeLayout.ALIGN_PARENT_RIGHT:RelativeLayout.ALIGN_PARENT_LEFT);
        pos.bottomMargin=dp(y);
        if(right) pos.rightMargin=dp(x); else pos.leftMargin=dp(x);
        overlay.addView(button,pos);
        button.setOnTouchListener((view,event)-> {
            int action=event.getActionMasked();
            if(action==MotionEvent.ACTION_DOWN) key(code,true);
            if(action==MotionEvent.ACTION_UP || action==MotionEvent.ACTION_CANCEL) key(code,false);
            return true;
        });
    }
    private void addTouchControls() {
        RelativeLayout overlay=new RelativeLayout(this);
        overlay.setMotionEventSplittingEnabled(true);
        View look=new View(this);
        RelativeLayout.LayoutParams area=new RelativeLayout.LayoutParams(getResources().getDisplayMetrics().widthPixels/2,-1);
        area.addRule(RelativeLayout.ALIGN_PARENT_RIGHT);
        overlay.addView(look,area);
        overlay.addOnLayoutChangeListener((view,l,t,r,b,oldL,oldT,oldR,oldB)-> {
            int width=(r-l)/2;
            if(area.width!=width && width>0) {
                area.width=width;
                look.setLayoutParams(area);
            }
        });
        look.setOnTouchListener(new View.OnTouchListener() {
            int pointer=-1; float x,y;
            public boolean onTouch(View view,MotionEvent event) {
                int action=event.getActionMasked();
                if(action==MotionEvent.ACTION_DOWN) { pointer=event.getPointerId(0); x=event.getX(); y=event.getY(); }
                else if(action==MotionEvent.ACTION_MOVE) {
                    int i=event.findPointerIndex(pointer);
                    if(i>=0) { float nx=event.getX(i),ny=event.getY(i); onNativeMouse(0,MotionEvent.ACTION_MOVE,(nx-x)*0.5f,(ny-y)*0.5f,true); x=nx; y=ny; }
                } else if(action==MotionEvent.ACTION_UP || action==MotionEvent.ACTION_CANCEL) pointer=-1;
                return true;
            }
        });
        button(overlay,"↑",KeyEvent.KEYCODE_W,76,132,false);
        button(overlay,"←",KeyEvent.KEYCODE_A,12,76,false);
        button(overlay,"↓",KeyEvent.KEYCODE_S,76,76,false);
        button(overlay,"→",KeyEvent.KEYCODE_D,140,76,false);
        button(overlay,"Attack",KeyEvent.KEYCODE_ENTER,12,76,true);
        button(overlay,"Jump",KeyEvent.KEYCODE_SPACE,80,20,true);
        button(overlay,"Block",KeyEvent.KEYCODE_CTRL_RIGHT,12,132,true);
        button(overlay,"Menu",KeyEvent.KEYCODE_ESCAPE,12,20,false);
        button(overlay,"Use",KeyEvent.KEYCODE_CTRL_LEFT,148,20,false);
        button(overlay,"Throw",KeyEvent.KEYCODE_Q,148,20,true);
        fightButton=new Button(this);
        fightButton.setText("New fight");
        fightButton.setAllCaps(false);
        fightButton.setTextSize(13);
        fightButton.setAlpha(0.8f);
        fightButton.setEnabled(false);
        RelativeLayout.LayoutParams fightPos=new RelativeLayout.LayoutParams(dp(116),dp(48));
        fightPos.addRule(RelativeLayout.ALIGN_PARENT_TOP);
        fightPos.addRule(RelativeLayout.ALIGN_PARENT_LEFT);
        fightPos.topMargin=dp(12);
        fightPos.leftMargin=dp(12);
        overlay.addView(fightButton,fightPos);
        fightButton.setOnClickListener(view-> {
            for(int code:new HashSet<>(heldKeys)) key(code,false);
            fightButton.setEnabled(false);
            nativeNewFight();
        });
        campaignButton=new Button(this);
        campaignButton.setText("Campaign / saves");
        campaignButton.setAllCaps(false);
        campaignButton.setTextSize(13);
        campaignButton.setAlpha(0.8f);
        campaignButton.setEnabled(false);
        RelativeLayout.LayoutParams campaignPos=new RelativeLayout.LayoutParams(dp(148),dp(48));
        campaignPos.addRule(RelativeLayout.ALIGN_PARENT_TOP);
        campaignPos.addRule(RelativeLayout.ALIGN_PARENT_LEFT);
        campaignPos.topMargin=dp(62); campaignPos.leftMargin=dp(12);
        overlay.addView(campaignButton,campaignPos);
        campaignButton.setOnClickListener(view->new android.app.AlertDialog.Builder(this)
            .setTitle("Campaign and saves")
            .setItems(new String[]{"New campaign · Medium","Save · quick slot","Load quick save","Load checkpoint"},(dialog,index)-> {
                Runnable action=()-> {
                    for(int code:new HashSet<>(heldKeys)) key(code,false);
                    campaignButton.setEnabled(false);
                    nativeSessionAction(index+1);
                };
                if(index==1) action.run();
                else new android.app.AlertDialog.Builder(this).setTitle(index==0?"Start a new campaign?":"Load saved progress?")
                    .setMessage("This replaces the current unsaved session.")
                    .setNegativeButton("Cancel",null).setPositiveButton("Continue",(confirm,which)->action.run()).show();
            }).setNegativeButton("Cancel",null).show());
        requestedEnhanced=initialEnhanced();
        visualButton=new Button(this);
        visualButton.setAllCaps(false);
        visualButton.setTextSize(13);
        visualButton.setAlpha(0.8f);
        visualButton.setText("Loading…");
        visualButton.setEnabled(false);
        RelativeLayout.LayoutParams visualPos=new RelativeLayout.LayoutParams(dp(210),dp(48));
        visualPos.addRule(RelativeLayout.ALIGN_PARENT_TOP);
        visualPos.addRule(RelativeLayout.ALIGN_PARENT_RIGHT);
        visualPos.topMargin=dp(12);
        visualPos.rightMargin=dp(12);
        overlay.addView(visualButton,visualPos);
        fpsLabel=new TextView(this);
        fpsLabel.setTextColor(0xffffffff);
        fpsLabel.setBackgroundColor(0x99000000);
        fpsLabel.setTextSize(13);
        fpsLabel.setPadding(dp(8),dp(4),dp(8),dp(4));
        // Updating Android Views can otherwise vote for 60 Hz independently
        // of the Vulkan SurfaceView. Keep the overlay's vote consistent.
        int refresh=getIntent().getIntExtra("refresh",120);
        if(android.os.Build.VERSION.SDK_INT>=35 && refresh>0) {
            visualButton.setRequestedFrameRate(View.REQUESTED_FRAME_RATE_CATEGORY_HIGH);
            fpsLabel.setRequestedFrameRate(View.REQUESTED_FRAME_RATE_CATEGORY_HIGH);
        }
        RelativeLayout.LayoutParams fpsPos=new RelativeLayout.LayoutParams(-2,-2);
        fpsPos.addRule(RelativeLayout.ALIGN_PARENT_TOP);
        fpsPos.addRule(RelativeLayout.ALIGN_PARENT_RIGHT);
        fpsPos.topMargin=dp(162);
        fpsPos.rightMargin=dp(16);
        overlay.addView(fpsLabel,fpsPos);
        visualButton.setOnClickListener(view-> {
            requestedEnhanced=!requestedEnhanced;
            nativeSetEnhanced(requestedEnhanced);
            getPreferences(MODE_PRIVATE).edit().putBoolean("enhanced",requestedEnhanced).apply();
        });
        requestedUpscale=initialUpscale();
        upscaleButton=new Button(this);
        upscaleButton.setAllCaps(false);
        upscaleButton.setTextSize(13);
        upscaleButton.setAlpha(0.8f);
        upscaleButton.setText("Loading…");
        upscaleButton.setEnabled(false);
        if(android.os.Build.VERSION.SDK_INT>=35 && refresh>0) upscaleButton.setRequestedFrameRate(View.REQUESTED_FRAME_RATE_CATEGORY_HIGH);
        RelativeLayout.LayoutParams upscalePos=new RelativeLayout.LayoutParams(dp(210),dp(48));
        upscalePos.addRule(RelativeLayout.ALIGN_PARENT_TOP);
        upscalePos.addRule(RelativeLayout.ALIGN_PARENT_RIGHT);
        upscalePos.topMargin=dp(62);
        upscalePos.rightMargin=dp(12);
        overlay.addView(upscaleButton,upscalePos);
        upscaleButton.setOnClickListener(view-> {
            requestedUpscale=!requestedUpscale;
            nativeSetUpscaled(requestedUpscale);
            getPreferences(MODE_PRIVATE).edit().putBoolean("upscale",requestedUpscale).apply();
        });
        claritySettings=getPreferences(MODE_PRIVATE).getInt("claritySettings",13);
        clarityEnabled=initialClarity()!=0;
        if(clarityEnabled) claritySettings=initialClarity();
        clarityButton=new Button(this);
        clarityButton.setAllCaps(false);
        clarityButton.setTextSize(13);
        clarityButton.setAlpha(0.8f);
        clarityButton.setText("Loading…");
        clarityButton.setEnabled(false);
        if(android.os.Build.VERSION.SDK_INT>=35 && refresh>0) clarityButton.setRequestedFrameRate(View.REQUESTED_FRAME_RATE_CATEGORY_HIGH);
        RelativeLayout.LayoutParams clarityPos=new RelativeLayout.LayoutParams(dp(210),dp(48));
        clarityPos.addRule(RelativeLayout.ALIGN_PARENT_TOP);
        clarityPos.addRule(RelativeLayout.ALIGN_PARENT_RIGHT);
        clarityPos.topMargin=dp(112);
        clarityPos.rightMargin=dp(12);
        overlay.addView(clarityButton,clarityPos);
        clarityButton.setOnClickListener(view->showClaritySettings());
        mLayout.addView(overlay,new RelativeLayout.LayoutParams(-1,-1));
    }
    @Override protected String[] getLibraries() {
        return new String[]{"SDL2", "openal", "SurrealVideo", "runeclassic"};
    }
    @Override public void setOrientationBis(int width,int height,boolean resizable,String hint) {
        String landscape=getIntent().getBooleanExtra("reverseLandscape",false)?"LandscapeRight":"LandscapeLeft LandscapeRight";
        super.setOrientationBis(width,height,resizable,landscape);
    }
    @Override protected void onCreate(Bundle state) {
        try (InputStream input=getAssets().open("SurrealEngine.pk3");
             FileOutputStream output=new FileOutputStream(new File(getFilesDir(),"SurrealEngine.pk3"))) {
            byte[] bytes=new byte[65536];
            int count;
            while((count=input.read(bytes))!=-1) output.write(bytes,0,count);
        } catch(Exception e) { throw new RuntimeException("Could not prepare game resources",e); }
        super.onCreate(state);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        if(getIntent().getBooleanExtra("reverseLandscape",false))
            setRequestedOrientation(android.content.pm.ActivityInfo.SCREEN_ORIENTATION_REVERSE_LANDSCAPE);
        int refresh=getIntent().getIntExtra("refresh",120);
        if(refresh>0) {
            WindowManager.LayoutParams params=getWindow().getAttributes();
            params.preferredRefreshRate=refresh;
            getWindow().setAttributes(params);
            if(android.os.Build.VERSION.SDK_INT>=30) {
                ((SurfaceView)mSurface).getHolder().addCallback(new SurfaceHolder.Callback() {
                    public void surfaceCreated(SurfaceHolder holder) { holder.getSurface().setFrameRate(refresh,Surface.FRAME_RATE_COMPATIBILITY_DEFAULT); }
                    public void surfaceChanged(SurfaceHolder holder,int format,int width,int height) { holder.getSurface().setFrameRate(refresh,Surface.FRAME_RATE_COMPATIBILITY_DEFAULT); }
                    public void surfaceDestroyed(SurfaceHolder holder) {}
                });
            }
        }
        addTouchControls();
        if(android.os.Build.VERSION.SDK_INT>=35 && refresh>0) {
            mLayout.setRequestedFrameRate(View.REQUESTED_FRAME_RATE_CATEGORY_HIGH);
            getWindow().getDecorView().setRequestedFrameRate(View.REQUESTED_FRAME_RATE_CATEGORY_HIGH);
        }
    }
    @Override protected void onPause() {
        controlsVisible=false;
        if(visualButton!=null) visualButton.removeCallbacks(updateVisualStatus);
        for(int code:new HashSet<>(heldKeys)) key(code,false);
        super.onPause();
    }
    @Override protected void onResume() {
        super.onResume();
        controlsVisible=true;
        if(visualButton!=null) {
            visualButton.removeCallbacks(updateVisualStatus);
            visualButton.post(updateVisualStatus);
        }
    }
    @Override protected void onDestroy() {
        super.onDestroy();
        // SDL has joined the engine thread. The engine's process-wide native
        // registries require a fresh process for the next game session.
        android.os.Process.killProcess(android.os.Process.myPid());
    }
    @Override protected String[] getArguments() {
        ArrayList<String> args=new ArrayList<>();
        args.add("--direct");
        args.add("--close-menu");
        args.add("--url="+getIntent().getStringExtra("map"));
        if(getIntent().getStringExtra("map")==null) args.set(2,"--url=DM-Hildir.run");
        args.add("--maxfps="+getIntent().getIntExtra("fps",0));
        args.add("--visual-enhanced="+(initialEnhanced()?1:0));
        args.add("--clarity="+initialClarity());
        args.add("--world-features="+initialWorldFeatures());
        args.add("--upscale="+(initialUpscale()?1:0));
        args.add("--frame-pacing="+getIntent().getIntExtra("pacing",1));
        if(getIntent().hasExtra("seed")) args.add("--probe-seed="+getIntent().getIntExtra("seed",1));
        if(getIntent().hasExtra("cameraFade")) args.add("--rune-camera-fade="+getIntent().getIntExtra("cameraFade",1));
        if(getIntent().hasExtra("cameraCoverage")) args.add("--rune-camera-coverage="+getIntent().getIntExtra("cameraCoverage",1));
        if(getIntent().getBooleanExtra("cameraProbe",false)) args.add("--probe-camera");
        String saveTest=getIntent().getStringExtra("saveTest");
        if(saveTest!=null) {
            if(!saveTest.matches("[A-Za-z0-9_-]+")) throw new IllegalArgumentException("Invalid save test name");
            args.add("--save-directory="+new File(getFilesDir(),"validation-saves/"+saveTest).getAbsolutePath());
        }
        if(getIntent().getBooleanExtra("saveFlow",false)) args.add("--probe-save-flow");
        if(getIntent().getBooleanExtra("ropeProbe",false)) args.add("--probe-rope");
        if(getIntent().hasExtra("resumeSlot")) args.add("--probe-resume-slot="+getIntent().getIntExtra("resumeSlot",-1));
        if(getIntent().hasExtra("mailbox")) args.add("--render-mailbox="+getIntent().getIntExtra("mailbox",1));
        int frames=getIntent().getIntExtra("frames",0);
        if(frames>0) {
            args.add("--maxframes="+frames);
            args.add("--capture-frame="+new File(getFilesDir(),"frame.ppm").getAbsolutePath());
        }
        int profile=getIntent().getIntExtra("profile",0);
        if(profile>0) args.add("--profile-frames="+profile);
        if(getIntent().getBooleanExtra("vulkanProbe",false)) args.add("--probe-vulkan");
        if(getIntent().hasExtra("omitHit")) args.add("--render-omit-hit="+getIntent().getIntExtra("omitHit",0));
        if(getIntent().hasExtra("inpassResolve")) args.add("--render-inpass-resolve="+getIntent().getIntExtra("inpassResolve",0));
        if(getIntent().hasExtra("discardHit")) args.add("--render-discard-hit="+getIntent().getIntExtra("discardHit",1));
        if(getIntent().getBooleanExtra("validation",false)) args.add("--vulkan-validation");
        if(getIntent().hasExtra("overlap")) args.add("--render-overlap="+getIntent().getIntExtra("overlap",0));
        if(getIntent().hasExtra("scale")) args.add("--render-scale="+getIntent().getFloatExtra("scale",1.0f));
        if(getIntent().hasExtra("images")) args.add("--swapchain-images="+getIntent().getIntExtra("images",3));
        if(getIntent().hasExtra("msaa")) args.add("--render-msaa="+getIntent().getIntExtra("msaa",2));
        if(getIntent().hasExtra("vsync")) args.add("--render-vsync="+getIntent().getIntExtra("vsync",1));
        int forward=getIntent().getIntExtra("forward",0);
        if(forward>0) args.add("--probe-forward-frames="+forward);
        int fire=getIntent().getIntExtra("fire",0);
        if(fire>0) args.add("--probe-fire-frame="+fire);
        String target=getIntent().getStringExtra("target");
        if(target!=null) args.add("--probe-target="+target);
        String enemy=getIntent().getStringExtra("enemy");
        String weaponProbe=getIntent().getStringExtra("weaponProbe");
        if(weaponProbe!=null) args.add("--probe-weapon="+weaponProbe);
        if(getIntent().getBooleanExtra("weaponTouch",false)) args.add("--probe-weapon-touch");
        if(getIntent().hasExtra("limbJoint")) args.add("--probe-limb-joint="+getIntent().getIntExtra("limbJoint",-1));
        if(enemy!=null) args.add("--probe-enemy="+enemy);
        if(getIntent().hasExtra("probeStart")) args.add("--probe-start="+getIntent().getStringExtra("probeStart"));
        if(getIntent().getBooleanExtra("checkReach",false)) args.add("--probe-check-reach");
        String shield=getIntent().getStringExtra("shield");
        if(shield!=null) args.add("--probe-shield="+shield);
        if(getIntent().hasExtra("enemyFrame")) args.add("--probe-enemy-frame="+getIntent().getIntExtra("enemyFrame",30));
        if(getIntent().hasExtra("fireHold")) args.add("--probe-fire-hold="+getIntent().getIntExtra("fireHold",60));
        if(getIntent().hasExtra("fireRepeat")) args.add("--probe-fire-repeat="+getIntent().getIntExtra("fireRepeat",0));
        if(getIntent().hasExtra("block")) args.add("--probe-block-frame="+getIntent().getIntExtra("block",0));
        if(getIntent().hasExtra("blockHold")) args.add("--probe-block-hold="+getIntent().getIntExtra("blockHold",600));
        if(getIntent().getBooleanExtra("traceCombat",false)) args.add("--trace-rune-combat");
        if(getIntent().getBooleanExtra("endurance",false)) args.add("--probe-endurance");
        args.add(new File(getFilesDir(),"game").getAbsolutePath());
        return args.toArray(new String[0]);
    }
}

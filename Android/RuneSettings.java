package org.runeclassic.port;

import android.content.SharedPreferences;
import java.util.LinkedHashMap;

/** One model for every occurrence of a setting, including Enhancements. */
final class RuneSettings {
    interface Listener { void changed(String key); }
    static final int PHYSICS_DEFAULT=1;
    static final String[] PHYSICS={"Legacy","Cinematic","Standard"};
    static final String[] LEVELS={"Off","Low","Medium","High"};
    static final String[] SWITCH={"Off","On"};
    static final class Item {
        final String key, name, hint; final String[] choices; final int defaultValue;
        int value;
        Item(String k,String n,String h,String[] c,int d) { key=k;name=n;hint=h;choices=c;defaultValue=d;value=d; }
        String label() { return key.equals("fov") ? value+"°" : choices==null ? value+"%" : choices[value]; }
    }
    final LinkedHashMap<String,Item> items=new LinkedHashMap<>();
    final SharedPreferences prefs;
    Listener listener;
    boolean comparing;
    RuneSettings(SharedPreferences p,int clarity,int world,boolean enhanced,boolean upscale) {
        prefs=p;
        add("graphicsPreset","Graphics preset","Quickly apply tuned video defaults for your device (Performance / Mali, Balanced / Mid-Range, High / Flagship, or Ultra). Changing individual video options switches this to Custom.",new String[]{"Custom","Performance (Mali)","Balanced (Mid-Range)","High (Flagship)","Ultra"},3);
        add("resolution","Rendering resolution","Percentage of display width and height. Lower values reduce GPU work.",new String[]{"Native (100%)","75%","50%","25%"},2);
        add("scalingMethod","Scaling method","Hardware Scaling uses dedicated display hardware. Snapdragon GSR runs Tier 2 SGSR v2 on the GPU. Hexagon NPU runs QuickSRNet 2x on Snapdragon 8 Elite (auto-falls back to SGSR v2 if unavailable).",new String[]{"Hardware Scaling","Snapdragon GSR","Hexagon NPU"},0);
        add("aa","Anti-aliasing","Smooths geometry edges. Higher MSAA levels require more GPU work.",new String[]{"Off","2× MSAA","4× MSAA"},2);
        add("taa","Temporal upscaling (SGSR v2)","Full-resolution temporal super-resolution with 16-phase Halton jitter, per-actor motion vectors, Catmull-Rom history, depth disocclusion rejection, and RCAS sharpening.",SWITCH,1);
        add("fps","Frame rate target","Controls how many frames the game tries to produce each second. Separate from display refresh.",new String[]{"30 FPS","60 FPS","120 FPS","144 FPS","165 FPS","Custom…"},2);
        add("fpsManual","Custom FPS","",null,120);
        add("refresh","Refresh rate","Requests a supported display mode. Android may choose another rate.",new String[]{"Automatic","60 Hz","90 Hz","120 Hz","144 Hz","165 Hz","Custom…"},3);
        add("refreshManual","Custom refresh","",null,120);
        add("pacing","Frame pacing","Synchronizes presentation with the display.",SWITCH,1);
        add("fov","Field of view","Base horizontal view at 4:3. Wider screens expand the sides automatically.",null,90);
        add("wideView","Widescreen framing","Automatic preserves vertical visibility as the screen gets wider.",new String[]{"Original","Automatic"},1);
        add("cameraDistance","Camera distance","Saved third-person camera distance. Also adjustable live with L2 + D-pad Up/Down.",new String[]{"First-person","Close","Normal","Far"},2);
        add("bloom","Bloom & color","Subtle highlight glow and warmer color tuning.",new String[]{"Original","Enhanced"},1);
        add("cinematicPost","Cinematic post-processing","ACES filmic tone mapping, screen-space god rays, subtle vignette, and underwater caustics in Remastered lighting.",SWITCH,1);
        add("screenFlashes","Screen flashes","Color tint flashes when taking damage, picking up items, or using bloodlust (WinDrv.WindowsClient ScreenFlashes).",SWITCH,1);
        add("fireEffects","Fire & combat effects","Fuller flames, rising embers and motion-aligned sparks, debris and blood droplets. Includes outdoor breath for living characters. Cosmetic only, with a shared particle budget.",new String[]{"Original","Enhanced"},1);
        add("smoothAnimation","Smooth animation","Cubic 60/120 FPS skeletal interpolation, seamless 8-way locomotion transitions, subtle torso banking lean, dual-wield stance polish, and continuous 3D weapon trails. Visual only.",new String[]{"Original","Enhanced"},1);
        add("gore","Gore presentation","Enhanced adds cosmetic tumbling fragments, wound shading, impact blood and corpse settling. Pickupable limbs and match rules stay unchanged.",new String[]{"Original","Enhanced"},1);
        add("snow","Weather override","Automatic follows changing outdoor weather; multiplayer follows the host. Always Off disables precipitation. Other choices force local snow or Nordic rain without changing anyone else. Roofs provide shelter.",new String[]{"Automatic","Always Off","Light Snow","Heavy Snow","Nordic Rain"},0);
        add("sharp","Adaptive sharpening","Restores fine contrast while limiting bright edge halos.",LEVELS,1);
        add("filter","Texture filtering","Keeps angled textures clear; limited by GPU support.",new String[]{"8×","16×"},1);
        add("shadow","Shadow / midtone lift","Reveals dark detail while preserving deep blacks.",LEVELS,1);
        add("pixelLighting","Lighting mode","Remastered adds nearby moving shadows, stronger light and material highlights.",new String[]{"Original","Remastered"},1);
        add("materialLighting","Material lighting","Physical adds roughness-aware GGX highlights and metal response. Requires Remastered lighting.",new String[]{"Classic","Physical"},1);
        add("environmentProbes","Local environment lighting","Baked room color and broad reflections. Static scenery only; prepared when first enabled. Requires Remastered lighting.",SWITCH,1);
        add("materialMaps","Material maps","Generated normal and roughness detail for Remastered lighting.",new String[]{"Original","Enhanced"},0);
        add("texturePack","Texture artwork","Work-in-progress remastered artwork. Unfinished or unavailable textures keep their original artwork.",new String[]{"Original","WIP 2×","WIP 4×"},0);
        add("water","Water rendering","Enhanced adds animated water and underwater distortion. Full scene uses the older scene reflection. Crest adds simulated waves, foam and refraction (experimental). Restart Open Rune after switching to or from Crest.",new String[]{"Original","Enhanced","Full scene (legacy)","Crest (experimental)"},3);
        add("shadowLights","Shadow-casting lights","Maximum nearby shadow-casting lights. Higher counts cost more rendering time. Requires Remastered lighting.",new String[]{"One nearby","Three nearby","Four nearby","Six nearby","Eight nearby"},1);
        add("ambientOcclusion","Ambient occlusion","Experimental contact shading around corners and objects. Off is recommended at native resolution until this effect is faster.",LEVELS,0);
        add("volumetricFog","Volumetric fog & light shafts","Ray-marched atmospheric torch haze and outdoor sun shafts. Moderate GPU cost; best on High/Ultra.",SWITCH,0);
        add("ssgi","Global illumination (SSGI)","Real-time screen-space indirect bounce light from torches, lava and sky. High GPU cost; best on Ultra.",SWITCH,0);
        add("reflections","Glossy reflections (SSR)","Real-time screen-space reflections on wet stone, ice, water and metal surfaces. Moderate-High GPU cost.",SWITCH,0);
        add("detail","Surface detail","Generated relief on stone and wood. High strengthens shading.",LEVELS,0);
        add("depth","Surface depth","Parallax on stone and wood. High uses 16 steps and costs more GPU time.",LEVELS,0);
        add("soundRemaster","Sound effects","Layered gameplay sounds (WIP). Restart Open Rune to apply. Missing or incompatible replacements use the original sound.",new String[]{"Original","Remastered (WIP)"},0);
        add("environment","Environmental sound","Room reverb and sound muffling through walls.",SWITCH,1);
        add("hrtf","Headphone spatial audio","Directional binaural audio; best with stereo headphones.",SWITCH,0);
        add("master","Master volume","Overall game volume.",null,100);
        add("music","Music volume","Music and ambient score.",null,100);
        add("effects","Effects volume","Combat, voices and environmental sounds.",null,100);
        add("sensitivity","Look sensitivity","Touch and controller camera sensitivity.",new String[]{"Very low","Low","Normal","High","Very high"},2);
        add("invert","Invert vertical look","Reverse vertical touch and controller look.",SWITCH,0);
        add("targetLock","Target lock-on","Toggle camera lock onto nearby opponents with Move-stick double-tap or gamepad left-stick click.",SWITCH,1);
        add("touch","Touch controls","Shown when no gamepad is connected. Menu always remains available.",SWITCH,1);
        add("rumble","Rumble","Impact feedback on supported controllers or devices.",SWITCH,1);
        add("rumbleStrength","Rumble intensity","Without strength control, weaker feedback uses shorter pulses.",null,65);
        add("rumbleOutput","Vibration output","Automatic prefers the active controller, then the device vibrator.",new String[]{"Automatic","Controller","Device"},0);
        add("combatImpact","Combat impact feel","Adds subtle camera kick and brief melee hitstop on confirmed hits and shield blocks. Multiplayer keeps hitstop off.",new String[]{"Off","Shake only","Full"},2);
        add("perfectParry","Perfect parry & riposte","Raising your shield just before a melee hit staggers the attacker and opens a brief riposte window (single-player).",SWITCH,1);
        add("opacity","Control opacity","Adjust the visibility of the on-screen controls.",new String[]{"35%","50%","65%","80%","100%"},2);
        add("counter","Show FPS","Displays engine FPS; actual display timing is measured separately.",SWITCH,1);
        add("networkDiagnostics","Network diagnostics","Multiplayer frame times, acknowledged round-trip time, snapshot gaps and transport timeouts. Timeouts are not a packet-loss measurement.",SWITCH,0);
        add("playerNames","Player names","Show names above players and bots. Team markers stay visible when names are hidden. The scoreboard always shows names and bot labels.",SWITCH,1);
        add("classicDeathMessages","Classic death messages","Use classic Rune text death messages in multiplayer and arena matches (RuneMultiPlayer.bClassicDeathMessages).",SWITCH,0);
        add("autoPickup","Auto-pickup items","Automatically pick up weapons and runes on touch in multiplayer and arena matches (RuneMultiPlayer.bAutoPickup).",SWITCH,0);
        add("networkSmoothing","Network smoothing","Adaptive smooths remote movement against packet jitter with a bounded buffer. Local controls stay responsive; gameplay remains server controlled.",new String[]{"Original","Adaptive"},1);
        add("hud","HUD style","Themed meters with independently saved positions and sizes.",new String[]{"Original","Open Rune"},1);
        add("language","Game language","Selects the language for Rune's in-game text and localized audio packages (requires matching game files, e.g. GOG German). Auto uses Language= from System/Rune.ini. Restart Open Rune to apply.",new String[]{"Auto (Rune.ini)","English (int)","Deutsch (det)","Français (frt)","Italiano (itt)","Español (est)","Русский (rut)","Português (BR) (ptb)"},0);
        add("physics","Physics mode","Standard uses energetic articulated bodies, recoverable knockdowns, hit reactions and throwable props. Cinematic softens forces. Legacy uses original gameplay physics. Bosses and scripted scenes stay protected. Multiplayer follows host rules.",PHYSICS,PHYSICS_DEFAULT);
        add("kick","Combat kicks","F / right-stick click. Raised shields absorb damage and most knockback.",SWITCH,1);
        add("bash","Shield bash","Double-tap Block. Brief stagger and small shove; raised shields counter it.",SWITCH,1);
        add("normalBloodlust","Leap & rush availability","Normal combat is the default: neither move needs or spends bloodlust. The shared 4-second cooldown and shield requirement remain. Choose Bloodlust only to restore the old requirement. Multiplayer follows the host.",new String[]{"Bloodlust only","Normal combat"},1);
        add("bloodlustMoves","Giant leap & shield rush","Giant leap is multiplayer-only: double-tap Jump. Shield rush works in campaign and multiplayer: hold Block and press Attack. Available without bloodlust by default, with a shared 4-second cooldown. Rush requires a shield. Eligible enemies and bots can use them too. Multiplayer follows the host.",new String[]{"Off","On"},1);
        add("dualWield","Dual wield","Use two light weapons and a weaker crossed block. Your shield stays in inventory; turn this off to use it again. Compatible Vikings can dual wield too.",new String[]{"Off","On"},1);
        add("tactics","Enemy tactics","Tactical humanoids use spacing, delayed defense, kicks and shield bashes. Bosses and scripted scenes keep their original behavior.",new String[]{"Original","Tactical"},1);
        add("difficulty","New campaign difficulty","Applies when you start a new campaign. Saves retain their difficulty.",new String[]{"Easy","Medium","Hard","Very hard"},1);
        // Adopt the requested normal-combat default once, preserving later opt-outs.
        if(!prefs.getBoolean("menu.normalMovesDefaultV2",false)){
            items.get("normalBloodlust").value=1;
            prefs.edit().putInt("menu.normalBloodlust",1).putBoolean("menu.normalMovesDefaultV2",true).apply();
        }
        // Existing installs retain their choices; old enabled relief equals Medium.
        if(!prefs.contains("menu.resolution") && prefs.contains("upscale")) {
            items.get("resolution").value=upscale?1:0;
            if(!prefs.contains("menu.scalingMethod"))items.get("scalingMethod").value=1;
        }
        items.get("bloom").value=enhanced?1:0;
        items.get("sharp").value=clarity&3;
        items.get("filter").value=(clarity&4)!=0?1:0;
        items.get("shadow").value=(clarity>>3)&3;
        items.get("pixelLighting").value=(world&768)!=0?1:0;
        items.get("materialMaps").value=(world>>10)&1;
        items.get("materialLighting").value=(world>>16)&1;
        items.get("environmentProbes").value=(world>>17)&1;
        items.get("volumetricFog").value=(world>>18)&1;
        items.get("ssgi").value=(world>>19)&1;
        items.get("reflections").value=(world>>20)&1;
        items.get("water").value=(world&2048)==0?0:(world&8192)!=0?2:prefs.getInt("menu.water",3)==3?3:1;
        Item shadowLights=items.get("shadowLights");
        shadowLights.value=bounded(shadowLights,prefs.getInt("menu.shadowLights",(world>>12)&1));
        items.get("ambientOcclusion").value=(world>>14)&3;
        items.get("environment").value=world&1;
        items.get("hrtf").value=(world>>3)&1;
        items.get("detail").value=(world&2)==0?0:Math.max(1,((world>>4)&3)==0?2:(world>>4)&3);
        items.get("depth").value=(world&4)==0?0:Math.max(1,((world>>6)&3)==0?2:(world>>6)&3);
    }
    private void add(String key,String name,String hint,String[] choices,int value) {
        Item item=new Item(key,name,hint,choices,value);
        item.value=bounded(item,prefs.getInt(key.equals("snow")?"menu.snowOverride":"menu."+key,value));
        items.put(key,item);
    }
    private static int bounded(Item item,int value) {
        if(item.key.equals("fov"))return Math.max(70,Math.min(120,value));
        if(item.key.equals("fpsManual")||item.key.equals("refreshManual"))return Math.max(30,Math.min(1000,value));
        return Math.max(0,Math.min(item.choices==null?100:item.choices.length-1,value));
    }
    int frameTarget(){return get("fps")==5?get("fpsManual"):new int[]{30,60,120,144,165}[get("fps")];}
    int refreshTarget(){return get("refresh")==6?get("refreshManual"):new int[]{0,60,90,120,144,165}[get("refresh")];}
    String label(String key) {
        if(key.equals("fps")&&get(key)==5)return "Custom "+frameTarget()+" FPS";
        if(key.equals("refresh")&&get(key)==6)return "Custom "+refreshTarget()+" Hz";
        return items.get(key).label();
    }
    void customRate(String key,int value) {
        if((!key.equals("fps")&&!key.equals("refresh"))||value<30||value>1000)throw new IllegalArgumentException("Enter a whole number from 30 to 1000");
        items.get(key+"Manual").value=value;
        items.get(key).value=items.get(key).choices.length-1;
        prefs.edit().putInt("menu."+key+"Manual",value).putInt("menu."+key,items.get(key).value).apply();
        if(listener!=null)listener.changed(key);
    }
    void textureWip(boolean enabled) {
        if(get("texturePack")>0)prefs.edit().putInt("menu.textureWipQuality",get("texturePack")).apply();
        int quality=Math.max(1,Math.min(2,prefs.getInt("menu.textureWipQuality",1)));
        set("texturePack",enabled?quality:0);
    }
    int characterChoice(boolean campaign) {
        int value=prefs.getInt(campaign?"campaignCharacter":"multiplayerCharacter",campaign?-1:0);
        int character=value&255,skin=(value>>8)&255;
        return value>=0&&value<=65535&&character<36&&skin<(character==11?2:1)?value:campaign?-1:0;
    }
    void characterChoice(boolean campaign,int character,int skin) {
        int value=character<0?-1:character|(skin<<8);
        prefs.edit().putInt(campaign?"campaignCharacter":"multiplayerCharacter",value).apply();
        if(listener!=null)listener.changed("character");
    }
    static String cleanPlayerName(String name){return name==null?"":name.trim().replaceAll(" +"," ");}
    static boolean validPlayerName(String name){
        if(name==null||name.isEmpty()||!name.equals(cleanPlayerName(name))||name.length()>24||name.getBytes(java.nio.charset.StandardCharsets.UTF_8).length>48)return false;
        for(int i=0;i<name.length();i++){char c=name.charAt(i);if(Character.isSurrogate(c)||Character.isISOControl(c)||Character.getType(c)==Character.FORMAT)return false;
            if(!(Character.isLetterOrDigit(c)||c==' '||c=='\''||c=='.'||c=='-'||c=='_'))return false;}
        return true;
    }
    String playerName(){String s=prefs.getString("multiplayer.playerName","");return validPlayerName(s)?s:"";}
    void playerName(String name){name=cleanPlayerName(name);if(!validPlayerName(name))throw new IllegalArgumentException("Use 1–24 letters/numbers, spaces, apostrophe, dot, hyphen or underscore.");prefs.edit().putString("multiplayer.playerName",name).apply();if(listener!=null)listener.changed("playerName");}
    int get(String key) { return items.get(key).value; }
    void set(String key,int value) {
        Item item=items.get(key);
        item.value=bounded(item,value);
        prefs.edit().putInt(key.equals("snow")?"menu.snowOverride":"menu."+key,item.value).apply();
        // Persist only the changed family: changing volume must not save a
        // diagnostic launch's resolution/effect override as the user's default.
        SharedPreferences.Editor legacy=prefs.edit();
        if(key.equals("bloom"))legacy.putBoolean("enhanced",get("bloom")!=0);
        if(key.equals("resolution"))legacy.putBoolean("upscale",get("resolution")!=0);
        if(key.equals("sharp")||key.equals("filter")||key.equals("shadow"))
            legacy.putBoolean("clarityEnabled",true).putInt("claritySettings",clarity());
        // Changing only mesh lighting preserves legacy quality encodings and
        // unrelated saved world effects, including during diagnostic overrides.
        if(key.equals("pixelLighting"))
            legacy.putInt("worldFeatures",(prefs.getInt("worldFeatures",world())&~768)|lightingBits());
        if(key.equals("detail")||key.equals("depth")||key.equals("environment")||key.equals("hrtf"))
            legacy.putInt("worldFeatures",world());
        int featureBit=key.equals("materialMaps")?1024:key.equals("shadowLights")?4096:key.equals("materialLighting")?65536:key.equals("environmentProbes")?131072:key.equals("volumetricFog")?262144:key.equals("ssgi")?524288:key.equals("reflections")?1048576:0;
        if(featureBit!=0) {legacy.putInt("worldFeatures",(prefs.getInt("worldFeatures",world())&~featureBit)|(item.value!=0?featureBit:0));comparing=false;}
        if(key.equals("ambientOcclusion")) {legacy.putInt("worldFeatures",(prefs.getInt("worldFeatures",world())&~49152)|(item.value<<14));comparing=false;}
        if(key.equals("water")) {legacy.putInt("worldFeatures",(prefs.getInt("worldFeatures",world())&~10240)|waterBits());comparing=false;}
        legacy.apply();
        if(key.equals("texturePack")) {
            comparing=false;
            if(item.value>0)prefs.edit().putInt("menu.textureWipQuality",item.value).apply();
        }
        if(key.equals("fireEffects")||key.equals("smoothAnimation")||key.equals("cinematicPost")||key.equals("snow")||key.equals("gore"))comparing=false;
        if(key.equals("bloom")||key.equals("sharp")||key.equals("filter")||key.equals("shadow")||key.equals("pixelLighting")||key.equals("detail")||key.equals("depth")||key.equals("environment")||key.equals("hrtf"))comparing=false;
        if(key.equals("scalingMethod")&&item.value>=1){
            Item taaItem=items.get("taa");
            if(taaItem!=null&&taaItem.value!=1){taaItem.value=1;prefs.edit().putInt("menu.taa",1).apply();}
        }
        if(key.equals("graphicsPreset")&&item.value>0&&!applyingPreset){
            applyGraphicsPreset(item.value);
            return;
        }
        if(!applyingPreset&&(key.equals("resolution")||key.equals("aa")||key.equals("taa")||key.equals("water")||key.equals("shadowLights")||key.equals("bloom")||key.equals("pixelLighting")||key.equals("volumetricFog")||key.equals("ssgi")||key.equals("reflections"))){
            Item gp=items.get("graphicsPreset");
            if(gp!=null&&gp.value!=0){gp.value=0;prefs.edit().putInt("menu.graphicsPreset",0).apply();}
        }
        if(listener!=null) listener.changed(key);
    }
    private boolean applyingPreset;
    void applyGraphicsPreset(int preset){
        applyingPreset=true;
        try {
            Item gp=items.get("graphicsPreset");
            if(gp!=null){gp.value=preset;prefs.edit().putInt("menu.graphicsPreset",preset).apply();}
            set("pixelLighting",1);
            set("materialLighting",1);
            set("environmentProbes",1);
            set("cinematicPost",1);
            if(preset==1){ // Performance (Entry/Mid Mali)
                set("resolution",2); // 50%
                set("aa",0); // Off
                set("taa",1); // Depth-reprojected TAAU On
                set("water",1); // Enhanced (single pass)
                set("shadowLights",0); // One nearby
                set("bloom",0); // Original
                set("volumetricFog",0);
                set("ssgi",0);
                set("reflections",0);
            }else if(preset==2){ // Balanced (Mid-Range Snapdragon / Flagship Mali)
                set("resolution",2); // 50%
                set("aa",1); // 2x MSAA
                set("taa",0); // Off
                set("water",1); // Enhanced
                set("shadowLights",0); // One nearby
                set("bloom",1); // Enhanced
                set("volumetricFog",0);
                set("ssgi",0);
                set("reflections",0);
            }else if(preset==3){ // High (Flagship Mobile)
                set("resolution",2); // 50%
                set("aa",2); // 4x MSAA
                set("taa",0); // Off
                set("water",3); // Crest FFT
                set("shadowLights",1); // Three nearby
                set("bloom",1); // Enhanced
                set("volumetricFog",1);
                set("ssgi",0);
                set("reflections",1);
            }else if(preset==4){ // Ultra (Native)
                set("resolution",0); // Native 100%
                set("aa",2); // 4x MSAA
                set("taa",0); // Off
                set("water",3); // Crest FFT
                set("shadowLights",3); // Six nearby
                set("bloom",1); // Enhanced
                set("volumetricFog",1);
                set("ssgi",1);
                set("reflections",1);
            }
        } finally {
            applyingPreset=false;
        }
        if(listener!=null) listener.changed("graphicsPreset");
    }
    int clarity() { return get("sharp")|(get("filter")<<2)|(get("shadow")<<3); }
    int lightingBits() { return get("pixelLighting")!=0?768:0; }
    int waterBits() { return get("water")==0?0:2048|(get("water")==2?8192:0); }
    int shadowBudget() { return new int[]{1,3,4,6,8}[get("shadowLights")]; }
    int world() { return get("environment")|(get("hrtf")<<3)|(get("detail")>0?2:0)|(get("depth")>0?4:0)|(get("detail")<<4)|(get("depth")<<6)|lightingBits()|(get("materialMaps")<<10)|waterBits()|(get("shadowLights")>0?4096:0)|(get("ambientOcclusion")<<14)|(get("materialLighting")<<16)|(get("environmentProbes")<<17)|(get("volumetricFog")<<18)|(get("ssgi")<<19)|(get("reflections")<<20); }
    void compare() { comparing=!comparing; if(listener!=null) listener.changed("compare"); }
    void reset(String[] keys) {
        for(String key:keys) { Item i=items.get(key); set(key,i.defaultValue); }
    }
}

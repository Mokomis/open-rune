"""Package the native Android prototype using an installed SDK and JDK."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import zipfile

p = argparse.ArgumentParser()
p.add_argument('--sdk', type=Path, required=True)
p.add_argument('--java-home', type=Path, required=True)
p.add_argument('--sdl-source', type=Path, required=True)
p.add_argument('--build-dir', type=Path, required=True)
p.add_argument('--strip', type=Path)
p.add_argument('--validation-layer', type=Path, help='Optional arm64 Khronos validation library for development checks')
args = p.parse_args()
root = Path(__file__).resolve().parent.parent
build = args.build_dir.resolve()
out = build / 'apk'
out.mkdir(exist_ok=True)
tools = args.sdk / 'build-tools/36.0.0'
android = args.sdk / 'platforms/android-35/android.jar'
env = dict(os.environ, JAVA_HOME=str(args.java_home))

def run(command):
    subprocess.run([str(x) for x in command], env=env, check=True)

assets = out / 'assets'
assets.mkdir(exist_ok=True)
shutil.copy2(build / 'SurrealEngine.pk3', assets / 'SurrealEngine.pk3')
licenses = assets / 'licenses'
licenses.mkdir(exist_ok=True)
shutil.copy2(root / 'LICENSE.md', licenses / 'SurrealEngine.txt')
shutil.copy2(root / 'Docs/RuneModel-THIRD-PARTY.txt', licenses / 'RuneModel.txt')
shutil.copy2(args.sdl_source / 'LICENSE.txt', licenses / 'SDL2.txt')
shutil.copy2(root / 'Thirdparty/openal-soft/COPYING', licenses / 'OpenAL.txt')
shutil.copy2(root / 'Thirdparty/sgsr/LICENSE', licenses / 'SnapdragonGSR.txt')
shutil.copy2(root / 'Thirdparty/cas/LICENSE', licenses / 'FidelityFX-CAS.txt')
shutil.copy2(root / 'Android/Swappy-LICENSE.txt', licenses / 'Swappy.txt')

classes = out / 'classes'
dex = out / 'dex'
classes.mkdir(exist_ok=True)
dex.mkdir(exist_ok=True)
java = list((args.sdl_source / 'android-project/app/src/main/java').rglob('*.java'))
java.append(root / 'Android/MainActivity.java')
run([args.java_home / 'bin/javac', '-source', '8', '-target', '8', '-classpath', android, '-d', classes, *java])
run([tools / 'd8', '--lib', android, '--min-api', '28', '--output', dex, *classes.rglob('*.class')])
unsigned = out / 'unsigned.apk'
run([tools / 'aapt2', 'link', '-o', unsigned, '--manifest', root / 'Android/AndroidManifest.xml', '-I', android, '-A', assets])
libraries = [build / 'libruneclassic.so', build / 'libSurrealVideo.so', build / 'SDL2/libSDL2.so', build / 'Thirdparty/openal-soft/libopenal.so']
if args.validation_layer:
    if args.validation_layer.name != 'libVkLayer_khronos_validation.so':
        p.error('--validation-layer must name libVkLayer_khronos_validation.so')
    libraries.append(args.validation_layer.resolve())
with zipfile.ZipFile(unsigned, 'a', zipfile.ZIP_STORED) as archive:
    archive.write(dex / 'classes.dex', 'classes.dex')
    for library in libraries:
        staged = out / library.name
        shutil.copy2(library, staged)
        if args.strip:
            run([args.strip, '--strip-debug', staged])
        archive.write(staged, 'lib/arm64-v8a/' + library.name)

aligned = out / 'aligned.apk'
run([tools / 'zipalign', '-P', '16', '-f', '4', unsigned, aligned])
keystore = out / 'debug.keystore'
if not keystore.exists():
    run([args.java_home / 'bin/keytool', '-genkeypair', '-keystore', keystore, '-storepass', 'android', '-keypass', 'android', '-alias', 'androiddebugkey', '-dname', 'CN=Rune Prototype Debug', '-keyalg', 'RSA', '-validity', '3650'])
apk = out / 'rune-classic-prototype.apk'
run([tools / 'apksigner', 'sign', '--ks', keystore, '--ks-pass', 'pass:android', '--key-pass', 'pass:android', '--out', apk, aligned])
run([tools / 'apksigner', 'verify', '--verbose', apk])
print(apk)

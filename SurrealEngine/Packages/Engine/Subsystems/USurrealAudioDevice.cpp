
#include "Precomp.h"
#include "RuneMenu.h"
#if defined(OPENRUNE_ENABLE_NETWORK)
#include "RuneNetwork.h"
#endif
#include "RuneBloodlustAudio.h"
#include "RenderDevice/VisualComparison.h"
#include "Packages/Engine/Actors/Info/UZoneInfo.h"
#include "USurrealAudioDevice.h"
#include "Engine.h"
#include "Package/PackageManager.h"
#include "Package/IniProperty.h"
#include "Utils/CommandLine.h"
#include "Packages/Engine/UViewport.h"
#include "Packages/Engine/Actors/UActor.h"
#include "Packages/Engine/Actors/Pawn/UPlayerPawn.h"
#include "Packages/Engine/Actors/Pawn/UPawn.h"
#include "Packages/Engine/Actors/Info/ULevelInfo.h"
#include "Packages/Engine/Resources/UMusic.h"
#include "Packages/Engine/Resources/USound.h"
#include "Packages/Engine/Resources/Level/ULevel.h"

static float square(float x) { return x * x; }

std::string USurrealAudioDevice::GetPropertyAsString(const NameString& propertyName) const
{
	if (propertyName == "Class")
		return "class'" + Class + "'";
	else if (propertyName == "UseFilter")
		return IniPropertyConverter<bool>::ToString(UseFilter);
	else if (propertyName == "UseSurround")
		return IniPropertyConverter<bool>::ToString(UseSurround);
	else if (propertyName == "UseStereo")
		return IniPropertyConverter<bool>::ToString(UseStereo);
	else if (propertyName == "UseCDMusic")
		return IniPropertyConverter<bool>::ToString(UseCDMusic);
	else if (propertyName == "UseDigitalMusic")
		return IniPropertyConverter<bool>::ToString(UseDigitalMusic);
	else if (propertyName == "UseSpatial")
		return IniPropertyConverter<bool>::ToString(UseSpatial);
	else if (propertyName == "UseReverb")
		return IniPropertyConverter<bool>::ToString(UseReverb);
	else if (propertyName == "Use3dHardware")
		return IniPropertyConverter<bool>::ToString(Use3dHardware);
	else if (propertyName == "LowSoundQuality")
		return IniPropertyConverter<bool>::ToString(LowSoundQuality);
	else if (propertyName == "ReverseStereo")
		return IniPropertyConverter<bool>::ToString(ReverseStereo);
	else if (propertyName == "Latency")
		return IniPropertyConverter<int>::ToString(Latency);
	else if (propertyName == "OutputRate")
		return IniPropertyConverter<AudioFrequency>::ToString(OutputRate);
	else if (propertyName == "Channels")
		return IniPropertyConverter<int>::ToString(Channels);
	else if (propertyName == "MusicVolume")
		return IniPropertyConverter<uint8_t>::ToString(MusicVolume);
	else if (propertyName == "SoundVolume")
		return IniPropertyConverter<uint8_t>::ToString(SoundVolume);
	else if (propertyName == "AmbientFactor")
		return IniPropertyConverter<float>::ToString(AmbientFactor);

	LogMessage("Queried unknown property for SurrealAudioDevice: " + propertyName.ToString());
	return {};
}

void USurrealAudioDevice::SetPropertyFromString(const NameString& propertyName, const std::string& value)
{
	if (propertyName == "UseFilter")
		UseFilter = IniPropertyConverter<bool>::FromString(value);
	else if (propertyName == "UseSurround")
		UseSurround = IniPropertyConverter<bool>::FromString(value);
	else if (propertyName == "UseStereo")
		UseStereo = IniPropertyConverter<bool>::FromString(value);
	else if (propertyName == "UseCDMusic")
		UseCDMusic = IniPropertyConverter<bool>::FromString(value);
	else if (propertyName == "UseDigitalMusic")
		UseDigitalMusic = IniPropertyConverter<bool>::FromString(value);
	else if (propertyName == "UseSpatial")
		UseSpatial = IniPropertyConverter<bool>::FromString(value);
	else if (propertyName == "UseReverb")
		UseReverb = IniPropertyConverter<bool>::FromString(value);
	else if (propertyName == "Use3dHardware")
		Use3dHardware = IniPropertyConverter<bool>::FromString(value);
	else if (propertyName == "LowSoundQuality")
		LowSoundQuality = IniPropertyConverter<bool>::FromString(value);
	else if (propertyName == "ReverseStereo")
		ReverseStereo = IniPropertyConverter<bool>::FromString(value);
	else if (propertyName == "Latency")
		Latency = IniPropertyConverter<int>::FromString(value);
	else if (propertyName == "OutputRate")
		OutputRate = IniPropertyConverter<AudioFrequency>::FromString(value);
	else if (propertyName == "Channels")
		Channels = IniPropertyConverter<int>::FromString(value);
	else if (propertyName == "MusicVolume")
		MusicVolume = IniPropertyConverter<uint8_t>::FromString(value);
	else if (propertyName == "SoundVolume")
		SoundVolume = IniPropertyConverter<uint8_t>::FromString(value);
	else if (propertyName == "AmbientFactor")
		AmbientFactor = IniPropertyConverter<float>::FromString(value);
	else
		LogMessage("Setting unknown property for SurrealAudioDevice: " + propertyName.ToString());

	engine->packages->SetIniValue("System", Class, propertyName, value);
}

void USurrealAudioDevice::LoadProperties(const NameString& from)
{
	NameString name_from = from;

	if (from == "")
		name_from = NameString(Class);

	UseFilter = IniPropertyConverter<bool>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "UseFilter", UseFilter);
	UseSurround = IniPropertyConverter<bool>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "UseSurround", UseSurround);
	UseStereo = IniPropertyConverter<bool>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "UseStereo", UseStereo);
	UseCDMusic = IniPropertyConverter<bool>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "UseCDMusic", UseCDMusic);
	UseDigitalMusic = IniPropertyConverter<bool>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "UseDigitalMusic", UseDigitalMusic);
	UseSpatial = IniPropertyConverter<bool>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "UseSpatial", UseSpatial);
	UseReverb = IniPropertyConverter<bool>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "UseReverb", UseReverb);
	Use3dHardware = IniPropertyConverter<bool>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "Use3dHardware", Use3dHardware);
	LowSoundQuality = IniPropertyConverter<bool>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "LowSoundQuality", LowSoundQuality);
	ReverseStereo = IniPropertyConverter<bool>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "ReverseStereo", ReverseStereo);
	Latency = IniPropertyConverter<int>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "Latency", Latency);
	OutputRate = IniPropertyConverter<AudioFrequency>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "OutputRate", OutputRate);
	Channels = IniPropertyConverter<int>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "Channels", Channels);
	MusicVolume = IniPropertyConverter<uint8_t>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "MusicVolume", MusicVolume);
	SoundVolume = IniPropertyConverter<uint8_t>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "SoundVolume", SoundVolume);
	AmbientFactor = IniPropertyConverter<float>::FromIniFile(*engine->packages->GetIniFile("System"), name_from, "AmbientFactor", AmbientFactor);
}

void USurrealAudioDevice::SaveConfig()
{
	engine->packages->SetIniValue("System", Class, "UseFilter", IniPropertyConverter<bool>::ToString(UseFilter));
	engine->packages->SetIniValue("System", Class, "UseSurround", IniPropertyConverter<bool>::ToString(UseSurround));
	engine->packages->SetIniValue("System", Class, "UseStereo", IniPropertyConverter<bool>::ToString(UseStereo));
	engine->packages->SetIniValue("System", Class, "UseCDMusic", IniPropertyConverter<bool>::ToString(UseCDMusic));
	engine->packages->SetIniValue("System", Class, "UseDigitalMusic", IniPropertyConverter<bool>::ToString(UseDigitalMusic));
	engine->packages->SetIniValue("System", Class, "UseSpatial", IniPropertyConverter<bool>::ToString(UseSpatial));
	engine->packages->SetIniValue("System", Class, "UseReverb", IniPropertyConverter<bool>::ToString(UseReverb));
	engine->packages->SetIniValue("System", Class, "Use3dHardware", IniPropertyConverter<bool>::ToString(Use3dHardware));
	engine->packages->SetIniValue("System", Class, "LowSoundQuality", IniPropertyConverter<bool>::ToString(LowSoundQuality));
	engine->packages->SetIniValue("System", Class, "ReverseStereo", IniPropertyConverter<bool>::ToString(ReverseStereo));
	engine->packages->SetIniValue("System", Class, "Latency", IniPropertyConverter<int>::ToString(Latency));
	engine->packages->SetIniValue("System", Class, "OutputRate", IniPropertyConverter<AudioFrequency>::ToString(OutputRate));
	engine->packages->SetIniValue("System", Class, "Channels", IniPropertyConverter<int>::ToString(Channels));
	engine->packages->SetIniValue("System", Class, "MusicVolume", IniPropertyConverter<uint8_t>::ToString(MusicVolume));
	engine->packages->SetIniValue("System", Class, "SoundVolume", IniPropertyConverter<uint8_t>::ToString(SoundVolume));
	engine->packages->SetIniValue("System", Class, "AmbientFactor", IniPropertyConverter<float>::ToString(AmbientFactor));
}

void USurrealAudioDevice::InitDevice()
{
	// TODO: Add configurable option for audio device
	// TODO: Add configurable option for audio output frequency
	// TODO: Add option for number of sound channels
	// TODO: Add option for music buffer count
	// TODO: Add option for music buffer size
	// m_Device = AudioDevice::Create(48000, 256, 16, 256);
	m_Device = AudioDevice::Create(OutputRate.frequency, 256, 16, 256);
	LogMessage("Audio device initialized");
}

void USurrealAudioDevice::ShutdownDevice()
{
	m_Device.reset();
	LogMessage("Audio device has been shut down");
}

void USurrealAudioDevice::SetViewport(UViewport* InViewport)
{
	if (m_Viewport != InViewport)
	{
		StopSounds();

		m_Viewport = InViewport;

		if (m_Viewport)
		{
			if (m_Viewport->Actor()->Song() && m_Viewport->Actor()->Transition() == MTRAN_None)
				m_Viewport->Actor()->Transition() = MTRAN_Instant;

			PlayingSounds.resize(std::min(Channels, m_Device->GetTotalChannels()));
		}
	}
}

void USurrealAudioDevice::Update(const mat4& listener)
{
	UpdateEnvironment();
	StartAmbience();
	UpdateAmbience();
	UpdateSounds(listener);
	UpdateMusic();

	const int music=RuneMenu::Music.load(), effects=RuneMenu::Effects.load();
    const float master=RuneMenu::Master.load()/100.0f;
    const float musicGain=music<0 ? MusicVolume/255.0f : music/100.0f;
    const float soundGain=effects<0 ? SoundVolume/255.0f : effects/100.0f;
    RuneMenu::ActualMusic.store((int)std::round(musicGain*100.0f));
    RuneMenu::ActualEffects.store((int)std::round(soundGain*100.0f));
    static int lastMenuAudio=-1;
    int menuAudio=RuneMenu::Master.load()+(RuneMenu::ActualMusic.load()<<7)+(RuneMenu::ActualEffects.load()<<14);
    if(menuAudio!=lastMenuAudio) {
        lastMenuAudio=menuAudio;
        LogMessage("RUNE_MENU_AUDIO master="+std::to_string(RuneMenu::Master.load())+" music="+std::to_string(RuneMenu::ActualMusic.load())+" effects="+std::to_string(RuneMenu::ActualEffects.load()));
    }
    m_Device->SetMusicVolume(musicGain*master);
    m_Device->SetSoundVolume(soundGain*master*0.5f);
	m_Device->Update();
}

void USurrealAudioDevice::UpdateEnvironment()
{
    int features = std::max(VisualComparison::AppliedWorldFeatures.load(), 0);
    bool enabled = engine->LaunchInfo.IsRune() && (features & 1) && UseReverb;
    m_Device->SetHeadphones((features & 8) != 0);
    float now = engine->LevelInfo ? engine->LevelInfo->TimeSeconds() : 0.0f;
    ProbeObstruction = now >= NextEnvironmentUpdate || now < NextEnvironmentUpdate - 0.3f || enabled != EnvironmentEnabled;
    EnvironmentEnabled = enabled;
    if (!ProbeObstruction) return;
    NextEnvironmentUpdate = now + 0.1f; // bounded 10 Hz world/door traces, independent of render FPS.
    UActor* listener = engine->CameraActor;
    auto* zone = listener ? listener->Region().Zone : nullptr;
    float wet = -1.0f, decay = 0.7f, hf = 0.7f;
    if (enabled && listener && engine->Level)
    {
        wet = 0.0f;
        if (zone && zone->bReverbZone())
        {
            wet = std::clamp(zone->MasterGain() / 255.0f, 0.0f, 0.8f);
            int delay = 0; for (int i=0;i<6;i++) delay = std::max(delay,(int)zone->Delay()[i]);
            decay = std::clamp(0.4f + delay * 0.012f, 0.4f, 3.0f);
            if (zone->CutoffHz() > 0) hf = std::clamp(zone->CutoffHz()/12000.0f,0.15f,0.9f);
        }
        else
        {
            // Dynamic 8-ray acoustic room-size and enclosure probing.
            // Computes real mean free path (average wall distance) and ceiling height
            // so narrow corridors, cavernous halls, and open skies sound distinct.
            vec3 p = engine->CameraLocation;
            const float maxDist = 1600.0f;
            const vec3 dirs[8] = {
                { 1.0f,  0.0f, 0.0f}, {-1.0f,  0.0f, 0.0f},
                { 0.0f,  1.0f, 0.0f}, { 0.0f, -1.0f, 0.0f},
                { 0.707f,  0.707f, 0.15f}, {-0.707f,  0.707f, 0.15f},
                { 0.0f,  0.0f, 1.0f}, { 0.0f,  0.0f, -1.0f}
            };
            TraceFlags envFlags; envFlags.world = true; envFlags.movers = true;
            int enclosed = 0; bool ceiling = false;
            float distSum = 0.0f;
            for (int i = 0; i < 8; i++)
            {
                auto hit = engine->Level->Collision.TraceFirstHit(p, p + dirs[i] * maxDist, listener, vec3(0.0f), envFlags);
                if (hit.Actor)
                {
                    enclosed++;
                    distSum += std::clamp(hit.Fraction, 0.02f, 1.0f) * maxDist;
                    if (i == 6) ceiling = true;
                }
            }
            if (enclosed >= 3)
            {
                float avgDist = distSum / float(enclosed);
                float enclosure = float(enclosed) / 8.0f;
                if (ceiling)
                {
                    // Indoor room: decay scales with room size, HF dampens in huge stone halls.
                    wet = std::clamp(0.14f + enclosure * 0.24f + (avgDist / 1600.0f) * 0.10f, 0.14f, 0.44f);
                    decay = std::clamp(0.45f + (avgDist / 1400.0f) * 2.15f, 0.45f, 2.65f);
                    hf = std::clamp(0.82f - (avgDist / 1600.0f) * 0.28f, 0.48f, 0.85f);
                }
                else if (enclosed >= 4)
                {
                    // Open-air courtyard or canyon: subtle distant wall slapback.
                    wet = std::clamp(0.06f + enclosure * 0.10f, 0.06f, 0.16f);
                    decay = std::clamp(0.55f + (avgDist / 1600.0f) * 0.90f, 0.55f, 1.45f);
                    hf = 0.72f;
                }
            }
        }
        if (zone && zone->bWaterZone()) { wet=0.25f; decay=0.6f; hf=0.12f; }
        // Smooth room transitions so moving from corridor to hall never pops.
        static float smoothWet = 0.0f, smoothDecay = 0.7f, smoothHf = 0.7f;
        smoothWet += (wet - smoothWet) * 0.35f;
        smoothDecay += (decay - smoothDecay) * 0.35f;
        smoothHf += (hf - smoothHf) * 0.35f;
        wet = smoothWet; decay = smoothDecay; hf = smoothHf;
    }
    m_Device->SetEnvironment(wet, decay, hf);
    static int lastZone=-1, lastEnabled=-1;
    int zoneIndex = listener ? listener->Region().ZoneNumber : -1;
    if (lastZone != zoneIndex || lastEnabled != (int)enabled)
    {
        LogMessage("RUNE_AUDIO_ENV enabled="+std::to_string(enabled)+" zone="+std::to_string(zoneIndex)+" wet="+std::to_string(wet)+" decay="+std::to_string(decay));
        lastZone=zoneIndex;lastEnabled=enabled;
    }
}

void USurrealAudioDevice::StartAmbience()
{
	if (!m_Viewport || !m_Viewport->Actor())
		return;

	bool Realtime = m_Viewport->IsRealtime() && m_Viewport->Actor()->Level()->Pauser() == "";
	if (Realtime)
	{
		UActor* ViewActor = m_Viewport->Actor()->ViewTarget() ? m_Viewport->Actor()->ViewTarget() : m_Viewport->Actor();
		int actorIndex = 0;
		for (UActor* Actor : m_Viewport->Actor()->XLevel()->Actors)
		{
			if (Actor && Actor->AmbientSound() && !(engine->LaunchInfo.IsRune() && IsRuneBloodlustSound(Actor,Actor->AmbientSound())) && dist_squared(ViewActor->Location(), Actor->Location()) <= square(Actor->WorldSoundRadius()))
			{
				int Id = actorIndex * 16 + SLOT_Ambient * 2;
				bool foundSound = false;
				for (size_t j = 0; j < PlayingSounds.size(); j++)
				{
					if (PlayingSounds[j].Id == Id)
					{
						foundSound = true;
						break;
					}
				}
				if (!foundSound)
					PlaySound(Actor, Id, Actor->AmbientSound(), Actor->Location(), AmbientFactor * Actor->SoundVolume() / 255.0f, Actor->WorldSoundRadius(), Actor->SoundPitch() / 64.0f, false);
			}
			actorIndex++;
		}
	}
}

void USurrealAudioDevice::UpdateAmbience()
{
	if (!m_Viewport || !m_Viewport->Actor())
		return;

	UActor* ViewActor = m_Viewport->Actor()->ViewTarget() ? m_Viewport->Actor()->ViewTarget() : m_Viewport->Actor();
	bool Realtime = m_Viewport->IsRealtime() && m_Viewport->Actor()->Level()->Pauser() == "";
	for (size_t i = 0; i < PlayingSounds.size(); i++)
	{
		PlayingSound& Playing = PlayingSounds[i];
		if ((Playing.Id & 14) == SLOT_Ambient * 2)
		{
			if ((engine->LaunchInfo.IsRune() && IsRuneBloodlustSound(Playing.Actor,Playing.Sound)) || Playing.Actor->bDeleteMe() || dist_squared(ViewActor->Location(), Playing.Actor->Location()) > square(Playing.Actor->WorldSoundRadius()) || Playing.Actor->AmbientSound() != Playing.Sound || !Realtime)
			{
				// Ambient sound went out of range
				StopSound(i);
			}
			else
			{
				// Update basic sound properties
				Playing.Volume = 2.0f * (AmbientFactor * Playing.Actor->SoundVolume() / 255.0f);
				Playing.Radius = Playing.Actor->WorldSoundRadius();
				Playing.Pitch = Playing.Actor->SoundPitch() / 64.0f;
			}
		}
	}
}

//
// Deliberately stores no state on PlayingSound. The slot is already packed into Id by
// NActor::PlaySound as (slot << 1), and this file already decodes it that way for
// SLOT_Ambient, so SLOT_Talk is recoverable the same way.
//
// PropertyOffsets only resolves the lip-sync properties inside its IsDeusEx() branch, so an
// unset offset doubles as the "this game has no lip sync" test: other games return on the
// first line and observe no behaviour change at all.
static bool HasLipSync()
{
	return PropOffsets_Pawn.nextPhoneme.DataOffset != ~(size_t)0;
}

void USurrealAudioDevice::UpdateLipSync(PlayingSound& Playing)
{
	if (!HasLipSync() || !Playing.Actor || !engine->LevelInfo)
		return;
	if ((Playing.Id & 14) != SLOT_Talk * 2)
		return;

	UPawn* pawn = UObject::TryCast<UPawn>(Playing.Actor);
	if (!pawn)
		return;

	float elapsedTime = engine->LevelInfo->TimeSeconds() - Playing.StartTime;
	uint8_t letter = Playing.Sound->GetLipsyncLetterAt(std::round(elapsedTime * 10.0f) / 10.0f); // Update 10 times per second, DX has a tween time of 0.1 seconds

	if (!letter)
		return;

	pawn->bIsSpeaking() = true;
	pawn->nextPhoneme() = std::string(1, letter);
}

// Called wherever a slot is torn down, so the mouth does not freeze mid-vowel.
void USurrealAudioDevice::ClearLipSync(PlayingSound& Playing)
{
	if (!HasLipSync() || !Playing.Actor)
		return;
	if ((Playing.Id & 14) != SLOT_Talk * 2)
		return;

	if (UPawn* pawn = UObject::TryCast<UPawn>(Playing.Actor))
	{
		pawn->bIsSpeaking() = false;
		pawn->nextPhoneme() = "X";   // X == MouthClosed
	}
}

void USurrealAudioDevice::UpdateSounds(const mat4& listener)
{
	if (!m_Viewport || !m_Viewport->Actor())
		return;

	UActor* ViewActor = m_Viewport->Actor()->ViewTarget() ? m_Viewport->Actor()->ViewTarget() : m_Viewport->Actor();
	for (size_t i = 0; i < PlayingSounds.size(); i++)
	{
		PlayingSound& Playing = PlayingSounds[i];

		if (Playing.Id != 0)
		{
			// Update positioning from actor, if available
			if (Playing.Actor)
				Playing.Location = Playing.Actor->Location();

			// Update the priority
			Playing.Priority = SoundPriority(m_Viewport, Playing.Location, Playing.Volume, Playing.Radius);

			UpdateLipSync(Playing);

			// Update the sound.
            bool newVoice = !Playing.IsActive;
			if (Playing.IsActive)
			{
				if (m_Device->IsPlaying((int)i))
				{
					m_Device->UpdateSound((int)i, Playing.Sound, Playing.Location, Playing.Volume, Playing.Radius, Playing.Pitch);
				}
				else
				{
					ClearLipSync(Playing);
					PlayingSounds[i] = {};
				}
			}
			else
			{
				m_Device->PlaySound((int)i, Playing.Sound, Playing.Location, Playing.Volume, Playing.Radius, Playing.Pitch);
				Playing.IsActive = true;
			}
            if (Playing.IsActive && (ProbeObstruction || newVoice))
            {
                float target = 0.0f;
                if (EnvironmentEnabled && Playing.Actor != ViewActor && engine->Level)
                {
                    TraceFlags flags; flags.world=true; flags.movers=true;
                    auto hit = engine->Level->Collision.TraceFirstHit(engine->CameraLocation, Playing.Location,
                        ViewActor, vec3(0.0f), flags);
                    if (hit.Actor)
                    {
                        // Multi-ray portal diffraction: probe left/right around pillars and doorways
                        // so sound wraps smoothly around corners instead of snapping 0% -> 100% muffled.
                        vec3 delta = Playing.Location - engine->CameraLocation;
                        vec3 flat(delta.x, delta.y, 0.0f);
                        float flatLen = length(flat);
                        int openPortals = 0;
                        if (flatLen > 32.0f)
                        {
                            vec3 side = vec3(-flat.y / flatLen, flat.x / flatLen, 0.0f) * 44.0f;
                            auto leftHit = engine->Level->Collision.TraceFirstHit(engine->CameraLocation + side, Playing.Location + side * 0.5f, ViewActor, vec3(0.0f), flags);
                            auto rightHit = engine->Level->Collision.TraceFirstHit(engine->CameraLocation - side, Playing.Location - side * 0.5f, ViewActor, vec3(0.0f), flags);
                            if (!leftHit.Actor) openPortals++;
                            if (!rightHit.Actor) openPortals++;
                        }
                        target = (openPortals == 2) ? 0.35f : (openPortals == 1 ? 0.65f : 1.0f);
                    }
                    else
                    {
                        target = 0.0f;
                    }
                }
                if (Playing.Occluded != (target > 0.5f))
                {
                    Playing.Occluded = target > 0.5f;
                    // Diagnostic only: in normal play this was >99% of all log lines.
                    static const bool logOcclusion = commandline && commandline->HasArg("", "--rune-audio-occlusion-log");
                    if (logOcclusion)
                        LogMessage("RUNE_AUDIO_OCCLUSION channel="+std::to_string(i)+" blocked="+std::to_string(Playing.Occluded));
                }
                Playing.Obstruction += (target - Playing.Obstruction) * 0.5f;
                m_Device->SetObstruction((int)i, EnvironmentEnabled ? Playing.Obstruction : 0.0f);
            }
		}
	}
}

void USurrealAudioDevice::UpdateMusic()
{
	if (m_Viewport && m_Viewport->Actor() && m_Viewport->Actor()->Transition() != MTRAN_None)
	{
		// To do: this needs to fade out the old song before switching

		if (CurrentSong)
		{
			m_Device->PlayMusic({});
			CurrentSong = nullptr;
		}

		CurrentSong = m_Viewport->Actor()->Song();
		CurrentSection = m_Viewport->Actor()->SongSection();

		if (CurrentSong && UseDigitalMusic)
		{
			int subsong = CurrentSection != 255 ? CurrentSection : 0;

			std::unique_ptr<AudioSource> source;
			if (CurrentSong->Format == "mp3" || CurrentSong->Format == "mp2")
				source = AudioSource::CreateMp3(CurrentSong->Data);
			else if (CurrentSong->Format == "ogg" || CurrentSong->Format == "event") // Some ogg files in Unreal 227 have event as format for some reason
				source = AudioSource::CreateOgg(CurrentSong->Data, true);
			else if (CurrentSong->Format == "wav")
				source = AudioSource::CreateWav(CurrentSong->Data);
			else
				source = AudioSource::CreateMod(CurrentSong->Data, true, subsong);

			if (source)
				m_Device->PlayMusic(std::move(source));
		}

		m_Viewport->Actor()->Transition() = MTRAN_None;
	}
}

bool USurrealAudioDevice::PlaySound(UActor* Actor, int Id, USound* Sound, vec3 Location, float Volume, float Radius, float Pitch, bool isTalk)
{
    if(engine->LaunchInfo.IsRune() && IsRuneBloodlustSound(Actor,Sound))return false;
#if defined(OPENRUNE_ENABLE_NETWORK)
    if(engine->NetworkAuthority && engine->NetworkCombatAuthority)
        engine->NetworkCombatAuthority->recordSound(Actor,Id,Sound,Location,Volume,Radius,Pitch);
#endif
	if (Radius <= 0.0) // Seems we have zero radius values. Lovely.
		Radius = 1500.0f;

	if (isTalk && engine->LaunchInfo.IsDeusEx())
	{
		// Should this still be directional?
		Volume *= 2.0f;
	}
	else
	{
		// Attempt to normalize volume around 1.0 as the values used by the original games are just really broken in general.
		if (Volume >= 8.0f)
			Volume = 0.8f; // Special check for announcer garbage
		else
			Volume = (Volume - 1.0f) * 0.25f + 1.0f;
	}

	if (!m_Viewport || !Sound)
		return false;

	// Allocate a new slot if requested
	if ((Id & 14) == 2 * SLOT_None)
		Id = 16 * --FreeSlot;

	float Priority = SoundPriority(m_Viewport, Location, Volume, Radius);

	// If already playing, stop it
	size_t Index = PlayingSounds.size();
	float BestPriority = Priority;
	for (size_t i = 0; i < PlayingSounds.size(); i++)
	{
		PlayingSound& Playing = PlayingSounds[i];
		if ((Playing.Id & ~1) == (Id & ~1))
		{
			// Skip if not interruptable.
			if (Id & 1)
				return 0;

			// Stop the sound.
			Index = i;
			break;
		}
		else if (Playing.Priority <= BestPriority)
		{
			Index = i;
			BestPriority = Playing.Priority;
		}
	}

	// If no sound, or its priority is overruled, stop it
	if (Index == PlayingSounds.size())
		return 0;

	Sound->GetSound();

	// Put the sound on the play-list
	StopSound(Index);
	PlayingSounds[Index] = PlayingSound(Actor, Id, Sound, Location, Volume, Radius, Pitch, Priority);
	PlayingSounds[Index].StartTime = engine->LevelInfo->TimeSeconds();

	return true;
}

void USurrealAudioDevice::ActorDestroyed(UActor* Actor)
{
	for (size_t i = 0; i < PlayingSounds.size(); i++)
	{
		if (PlayingSounds[i].Actor == Actor)
		{
			if ((PlayingSounds[i].Id & 14) == SLOT_Ambient * 2)
			{
				// Stop ambient sound when actor dies
				StopSound(i);
			}
			else
			{
				// Unbind regular sounds from actors
				PlayingSounds[i].Actor = nullptr;
			}
		}
	}
}

void USurrealAudioDevice::StopSound(UActor* Actor, int Id)
{
	for (size_t i = 0; i < PlayingSounds.size(); i++)
	{
		if (PlayingSounds[i].Actor == Actor && PlayingSounds[i].Id == Id)
		{
			StopSound(i);
			break;
		}
	}
}

void USurrealAudioDevice::StopSound(size_t index)
{
	PlayingSound& Playing = PlayingSounds[index];

	if (Playing.IsActive)
	{
		m_Device->StopSound((int)index);
		Playing.IsActive = false;
	}

	ClearLipSync(Playing);
	PlayingSounds[index] = {};
}

void USurrealAudioDevice::StopAllEffects()
{
	for (size_t i = 0; i < PlayingSounds.size(); i++)
		StopSound(i);
}

void USurrealAudioDevice::StopSounds()
{
	StopAllEffects();

	if (m_Device) m_Device->PlayMusic(nullptr); // Dedicated authority has no audio device.
	m_Viewport = nullptr;
}

void USurrealAudioDevice::BreakpointTriggered()
{
	if (m_Device)
	{
		m_Device->SetSoundVolume(0.0f);
		m_Device->Update();
	}
}

void USurrealAudioDevice::AddStats(Array<std::string>& lines)
{
	const int bufsize = 1024;
	char buffer[bufsize];
	int index = 0;
	for (const PlayingSound& sound : PlayingSounds)
	{
		if (sound.IsActive)
		{
			std::snprintf(buffer, bufsize - 1, "Channel %2i: Vol: %05.2f %s", index, sound.Volume, sound.Sound->Name.ToString().c_str());
		}
		else
		{
			if (index >= 10)
				std::snprintf(buffer, bufsize - 1, "Channel %i:  None", index);
			else
				std::snprintf(buffer, bufsize - 1, "Channel %i: None", index);
		}
		buffer[bufsize - 1] = 0;
		lines.push_back(buffer);
		index++;
	}
}

float USurrealAudioDevice::SoundPriority(UViewport* Viewport, vec3 Location, float Volume, float Radius)
{
	UActor* target = Viewport->Actor();
	if (target && Viewport->Actor()->ViewTarget())
		target = Viewport->Actor()->ViewTarget();
	return target ? std::max(Volume * (1.0f - length(Location - target->Location()) / Radius), 0.0f) : 0.0f;
}

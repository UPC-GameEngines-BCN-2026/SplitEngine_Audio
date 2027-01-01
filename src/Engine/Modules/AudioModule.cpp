#include "AudioModule.h"
#include <fmod_errors.h>   // FMOD_ErrorString
#include "Components/AudioSource.h"

namespace Engine 
{
    AudioModule* AudioModule::Instance = nullptr;

    AudioModule::AudioModule() {}

    AudioModule::~AudioModule() {}

    bool AudioModule::Init()
    {
        FMOD_RESULT result;

        result = FMOD::Studio::System::create(&m_System); // Create the Studio System object.
        if (result != FMOD_OK)
        {
            return false;
        }

        // Initialize the Studio system, which also initializes the Core system
        result = m_System->initialize(512, FMOD_STUDIO_INIT_NORMAL, FMOD_INIT_NORMAL, 0);
        if (result != FMOD_OK)
        {
            return false;
        }

        return true;
    }

    void AudioModule::Start()
    {
        AudioSource source{};
    }

    void AudioModule::Destroy() 
    {
        m_System->release();
    }

    void AudioModule::Update(float dt)
    {
        m_System->update(); //Important to call update every frame!
    }

    FMOD::Studio::EventInstance* AudioModule::CreateInstance(const std::string& path)
    {
        if (!m_System) return nullptr;

        auto it = m_Events.find(path);
        if (it == m_Events.end())
        {
            FMOD::Studio::EventDescription* description = nullptr;
            m_System->getEvent(path.c_str(), &description); 
            it = m_Events.emplace(path, description).first;
        }

        FMOD::Studio::EventInstance* instance = nullptr;
        it->second->createInstance(&instance);
        return instance;
    }

    void AudioModule::SetMasterVolume(float volume)
    {
        if (!m_System) return;

        FMOD::Studio::Bus* master = nullptr;
        m_System->getBus("bus:/", &master);
        master->setVolume(volume);
    }

    void AudioModule::SetDopplerScale(float scale)
    {
        if (!m_System) return;

        FMOD::System* core = nullptr;
        m_System->getCoreSystem(&core);
        core->set3DSettings(scale, 1.0f, 1.0f);
    }
}
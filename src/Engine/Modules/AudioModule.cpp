#include "AudioModule.h"
#include <fmod_errors.h>   // FMOD_ErrorString

namespace Engine 
{
    AudioModule* AudioModule::Instance = nullptr;

    AudioModule::AudioModule() {}

    AudioModule::~AudioModule() {}

    void AudioModule::Destroy() {}

    void AudioModule::Update(float dt)
    {
        m_System->update();
    }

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

    }
}
#include "Breaktime/BreaktimeModule.hpp"
#include "PluginConfig.hpp"
#include "main.hpp"
#include "unity.hpp"

DEFINE_TYPE(Breaktime, BreaktimeModule);

using namespace UnityEngine;
using namespace GlobalNamespace;
using namespace custom_types;

namespace Breaktime {
    void BreaktimeModule::Setup(BreaktimeManager* manager, AudioTimeSyncController* audioController){
        this->manager = manager;
        this->audioController = audioController;
        this->audioSource = get_gameObject()->AddComponent<AudioSource*>();
        get_gameObject()->SetActive(true);

        CreateScreen();
        screen->SetActive(false);
    }

    Helpers::Coroutine BreaktimeModule::StartBreak(float time){
        get_gameObject()->SetActive(true);

        PaperLogger.info("Getting Audio");
        UnityEngine::Networking::UnityWebRequest* www =
        UnityEngine::Networking::UnityWebRequestMultimedia::GetAudioClip(
            StringW("file://" + getPluginConfig().SoundPath.GetValue()), 
            AudioType::OGGVORBIS);

        co_yield reinterpret_cast<System::Collections::IEnumerator*>(CRASH_UNLESS(www->SendWebRequest()));
        PaperLogger.info("Got Audio");

        if (www->get_isDone()) 
        {
            AudioClip* clip = UnityEngine::Networking::DownloadHandlerAudioClip::GetContent(www);
            audioController->StartCoroutine(Helpers::CoroutineHelper::New(HandleBreak(time,
                BSML::Lite::FileToSprite(getPluginConfig().ImagePath.GetValue()), clip)));
            PaperLogger.info("Handling Break");
        }
        co_return;
    }

    Helpers::Coroutine BreaktimeModule::HandleBreak(float timeUnitlEnd, Sprite* sprite, AudioClip* clip){
        if (!breakHappening)
        {
            PaperLogger.info("Starting Break");
            CreateScreen();
            PaperLogger.info("Created Screen");
            breakHappening = true;
            auto endPoint = timeUnitlEnd + audioController->get_songTime();
            get_gameObject()->SetActive(true);
            SetupVisuals(sprite, clip);
            PaperLogger.info("Setup Visuals");
            audioController->StartCoroutine(Helpers::CoroutineHelper::New(UpdateText(endPoint)));
            ModifyVisuals();
            PaperLogger.info("Colored Icons");
            screen->SetActive(true);

            if (getPluginConfig().FadeOut.GetValue()){
                float o = 0.0f;
                while (image->get_color().a < getPluginConfig().ImageOpacity.GetValue()) {
                    co_yield nullptr;
                    Color color = getPluginConfig().ImageColor.GetValue();
                    image->set_color(Color(color.r, color.g, color.b, 
                        0.0f + o));
                    Color color1 = getPluginConfig().TextColor.GetValue();
                    text->set_color(Color(color1.r, color1.g, color1.b, 0.0f + o));
                    o = o + 0.025f;
                    }
            }
            
            while (!(audioController->get_songTime() > endPoint - 2))
            {
                co_yield nullptr;
            }
            
            if (getPluginConfig().FadeOut.GetValue()){
                float o = 0.0f;
                while (image->get_color().a > 0.0f) {
                    co_yield nullptr;
                    Color color = getPluginConfig().ImageColor.GetValue();
                    image->set_color(Color(color.r, color.g, color.b, 
                        getPluginConfig().ImageOpacity.GetValue() - o));
                    Color color1 = getPluginConfig().TextColor.GetValue();
                    text->set_color(Color(color1.r, color1.g, color1.b, 1.0f - o));
                    o = o + 0.025f;
                    }
            }

            screen->SetActive(false);
            breakHappening = false;
            PaperLogger.info("Break Finished");
        }
        co_return;
    }

    void BreaktimeModule::ModifyVisuals(){
        if (image)
        {
            Color color = getPluginConfig().ImageColor.GetValue();

            if (getPluginConfig().FadeOut.GetValue()){
                image->set_color(Color(color.r, color.g, color.b, 
                    0.0f));
            }else{
                image->set_color(Color(color.r, color.g, color.b, 
                    getPluginConfig().ImageOpacity.GetValue()));
            }
        }

        if (text)
        {
            Color color = getPluginConfig().TextColor.GetValue();
            
            if (getPluginConfig().FadeOut.GetValue()){
                text->set_color(Color(color.r, color.g, color.b, 
                    0.0f));
            }else{
                text->set_color(Color(color.r, color.g, color.b, 
                    1.0f));
            }
        }
    }

    Helpers::Coroutine BreaktimeModule::UpdateText(float endPoint){
        while (breakHappening){
            text->set_text(StringW(fmt::format("{:.2f}", (endPoint - audioController->get_songTime()) / audioController->get_timeScale())));
            co_yield reinterpret_cast<System::Collections::IEnumerator*>(WaitForSeconds::New_ctor(0.075f));
        }
        co_return;
    } 

    void BreaktimeModule::SetupVisuals(Sprite* sprite, AudioClip* audio){
        if (sprite)
        {
            sprite->get_texture()->set_wrapMode(TextureWrapMode::Clamp);
            image->set_sprite(sprite);
        }
        if (audio && getPluginConfig().SoundEnabled.GetValue() && screen->get_activeSelf())
        {
            audioSource->PlayOneShot(audio);
        }
    }

    void BreaktimeModule::CreateScreen()
    {
        if (!screen)
        {
            screen = BSML::Lite::CreateFloatingScreen({75, 75}, {0, 1.5f, 6}, {0, 0, 0}, 0, false, false)->get_gameObject();
            screen->SetActive(false);
        }else{
            screen->SetActive(true);
        }

        if (!image)
        {
            UI::VerticalLayoutGroup* vertical = BSML::Lite::CreateVerticalLayoutGroup(screen->get_transform());
            vertical->set_childAlignment(TextAnchor::MiddleCenter);

            Sprite* sprite = BSML::Lite::FileToSprite(getPluginConfig().ImagePath.GetValue());

            image = BSML::Lite::CreateImage(vertical->get_transform(), sprite,
                {0, 0}, {0.0f, 0.0f});

            if (round(getPluginConfig().ScaleX.GetValue()) == 
            round(getPluginConfig().ScaleY.GetValue())){
                image->set_preserveAspect(true);
            }

            UI::LayoutElement* elem = GetLayout(image->get_gameObject());
            elem->set_preferredHeight(50.0f * getPluginConfig().ScaleY.GetValue());
            elem->set_preferredWidth(70.0f * getPluginConfig().ScaleX.GetValue());

            text = BSML::Lite::CreateText(vertical->get_transform(), "", TMPro::FontStyles::Normal);
            text->set_alignment(TMPro::TextAlignmentOptions::Center);
            text->set_fontSize(20);

            if (!getPluginConfig().ShowText.GetValue())
            {
                text->get_gameObject()->SetActive(false);
            }
        }else{
            image->get_gameObject()->SetActive(true);
            if (getPluginConfig().ShowText.GetValue())
            {
                text->get_gameObject()->SetActive(true);
            }
        }

        auto settings = Object::FindObjectOfType<PlayerDataModel*>()->get_playerData()->get_playerSpecificSettings();

        if (settings->get_noTextsAndHuds()){
            screen->SetActive(false);
        }
    }

    void BreaktimeModule::Start(){
        manager->breakDetected = std::function<void(float)>([this](float f){
            PaperLogger.info("yo yo poggers break");
            this->BreakDetected(f);
        });
    }

    void BreaktimeModule::BreakDetected(float timeForNextNote){
        audioController->StartCoroutine(Helpers::CoroutineHelper::New(StartBreak(timeForNextNote - audioController->get_songTime())));
    }
}

#include "Breaktime/BreaktimeDummy.hpp"
#include "PluginConfig.hpp"
#include "main.hpp"

using namespace UnityEngine;
using namespace custom_types;

namespace Breaktime {

    void BreaktimeDummy::SpawnDummy(){
        CreateScreen();

        BSML::SharedCoroutineStarter::StartCoroutine(PlaySound());
    }

    Helpers::Coroutine BreaktimeDummy::PlaySound(){
        
        while (!createdUI){
            co_yield nullptr;
        }
    
        UnityEngine::Networking::UnityWebRequest* www =
        UnityEngine::Networking::UnityWebRequestMultimedia::GetAudioClip(
            StringW("file://" + getPluginConfig().SoundPath.GetValue()), 
            AudioType::OGGVORBIS);
    
        co_yield reinterpret_cast<System::Collections::IEnumerator*>(CRASH_UNLESS(www->SendWebRequest()));

        if (www->get_isDone()) 
        {
            AudioClip* clip = UnityEngine::Networking::DownloadHandlerAudioClip::GetContent(www);

            GameObject* audioClipGO = GameObject::New_ctor("Sound");

            UnityEngine::AudioSource* source =
                audioClipGO->AddComponent<AudioSource*>();
            source->set_playOnAwake(false);
            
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

            if (getPluginConfig().SoundEnabled.GetValue()){
                source->PlayOneShot(clip);

                co_yield reinterpret_cast<System::Collections::IEnumerator*>(CRASH_UNLESS(
                    UnityEngine::WaitForSeconds::New_ctor(1.0f)));
            }

            UnityEngine::Object::Destroy(source);
            UnityEngine::Object::Destroy(audioClipGO);
 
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

            Object::Destroy(screen);
            Object::Destroy(image);
            Object::Destroy(text);

            delete this;
        }
    }

    void BreaktimeDummy::CreateScreen(){
        createdUI = false;

        screen = BSML::Lite::CreateFloatingScreen({75, 75}, {0, 1.5f, 6}, {0, 0, 0}, 0, false, false)->get_gameObject();
        screen->SetActive(true);
        
        UI::VerticalLayoutGroup* vertical = BSML::Lite::CreateVerticalLayoutGroup(screen->get_transform());
        vertical->set_childAlignment(TextAnchor::MiddleCenter);

        Sprite* sprite = BSML::Lite::FileToSprite(getPluginConfig().ImagePath.GetValue());

        image = BSML::Lite::CreateImage(vertical->get_transform(), sprite,
            {0, 0}, {0.0f, 0.0f});

        if (getPluginConfig().ScaleX.GetValue() == 
            getPluginConfig().ScaleY.GetValue()){
            image->set_preserveAspect(true);
        }
        
        UI::LayoutElement* elem = GetLayout(image->get_gameObject());
        elem->set_preferredHeight(50.0f * getPluginConfig().ScaleY.GetValue());
        elem->set_preferredWidth(60.0f * getPluginConfig().ScaleX.GetValue());

        text = BSML::Lite::CreateText(vertical->get_transform(), "0.00", TMPro::FontStyles::Normal);
        text->set_alignment(TMPro::TextAlignmentOptions::Center);
        text->set_fontSize(20);

        if (!getPluginConfig().ShowText.GetValue())
        {
            text->get_gameObject()->SetActive(false);
        }

        Color color = getPluginConfig().ImageColor.GetValue();
        Color color1 = getPluginConfig().ImageColor.GetValue();

        if (getPluginConfig().FadeOut.GetValue()){
            image->set_color(Color(color.r, color.g, color.b, 0.0f));
            text->set_color(Color(color1.r, color1.g, color1.b, 0.0f));
        }else{
            image->set_color(Color(color.r, color.g, color.b, getPluginConfig().ImageOpacity.GetValue()));
            text->set_color(Color(color1.r, color1.g, color1.b, 1.0f));
        }

        createdUI = true;
    }
}
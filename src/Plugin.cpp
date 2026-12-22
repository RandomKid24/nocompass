#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>
#include <spdlog/sinks/basic_file_sink.h>

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

namespace
{
    constexpr auto kHUD = "_root.HUDMovieBaseInstance";
    constexpr std::string_view kCompass = "_root.HUDMovieBaseInstance.CompassShoutMeterHolder";
    constexpr std::string_view kQuestList = "_root.HUDMovieBaseInstance.QuestItemList";  // Compass Navigation Overhaul
    constexpr auto kMode = "DialogueMode";

    enum class Event
    {
        kHUDOpen,
        kDialogueOpen,
        kDialogueClose
    };

    // Some HUDs (Edge UI) rebuild HudElements in ValidateCrosshair() and lose the quest list, so the HUD stops
    // hiding and showing it. AddToHudElements() is the list's own function, the one CNO registers it with.
    void EnsureRegistered(RE::GFxValue& a_hud, RE::GFxValue& a_clip)
    {
        RE::GFxValue elements;
        if (!a_hud.GetMember("HudElements", &elements) || !elements.IsArray()) {
            return;
        }
        for (std::uint32_t i = 0, size = elements.GetArraySize(); i < size; ++i) {
            RE::GFxValue element;
            if (elements.GetElement(i, &element) && element == a_clip) {
                return;
            }
        }
        a_clip.Invoke("AddToHudElements");
        SKSE::log::info("Quest list was missing from the HUD elements, added");
    }

    // HUDMenu.as shows an element in a HUD mode only if it has a property named after that mode:
    //     HudElements[i]._visible = HudElements[i].hasOwnProperty(newHUDMode);
    // Deleting an element's DialogueMode property makes the HUD itself hide it and bring it back.
    void HideInDialogue(RE::GFxMovieView& a_movie, RE::GFxValue& a_hud, std::string_view a_path, Event a_event)
    {
        RE::GFxValue clip;
        if (!a_movie.GetVariable(&clip, a_path.data()) || !clip.IsObject()) {
            // Normal right after the HUD opens (not initialised yet), and for the quest list without CNO.
            if (a_event == Event::kDialogueOpen && a_path == kCompass) {
                SKSE::log::warn("{} not found, this HUD is not supported", a_path);
            }
            return;
        }

        if (clip.HasMember(kMode)) {
            clip.DeleteMember(kMode);
            SKSE::log::info("{} DialogueMode removed: {}", a_path, !clip.HasMember(kMode));
        }
        if (a_path == kQuestList) {
            EnsureRegistered(a_hud, clip);
        }

        // The HUD may have changed mode before we got here, so bring _visible in line with the current one.
        if (a_event == Event::kHUDOpen) {
            return;
        }
        bool visible = false;
        if (a_event == Event::kDialogueClose) {
            RE::GFxValue result;
            if (!a_hud.Invoke("CheckAgainstHudMode", &result, &clip, 1) || !result.IsBool()) {
                return;
            }
            visible = result.GetBool();
        }
        const auto visiblePath = std::string(a_path) + "._visible";
        a_movie.SetVariable(visiblePath.c_str(), RE::GFxValue(visible), RE::GFxMovie::SetVarType::kNormal);
    }

    void Apply(Event a_event)
    {
        const auto ui = RE::UI::GetSingleton();
        const auto menu = ui ? ui->GetMenu(RE::HUDMenu::MENU_NAME) : nullptr;
        if (!menu || !menu->uiMovie) {
            return;
        }
        RE::GFxValue hud;
        if (!menu->uiMovie->GetVariable(&hud, kHUD) || !hud.IsObject()) {
            return;
        }
        for (const auto path : { kCompass, kQuestList }) {
            HideInDialogue(*menu->uiMovie, hud, path, a_event);
        }
    }

    class MenuSink final : public RE::BSTEventSink<RE::MenuOpenCloseEvent>
    {
    public:
        RE::BSEventNotifyControl ProcessEvent(
            const RE::MenuOpenCloseEvent* a_event,
            RE::BSTEventSource<RE::MenuOpenCloseEvent>*) override
        {
            if (a_event) {
                const std::string_view name = a_event->menuName.c_str();
                if (name == RE::DialogueMenu::MENU_NAME) {
                    const auto event = a_event->opening ? Event::kDialogueOpen : Event::kDialogueClose;
                    SKSE::GetTaskInterface()->AddTask([event] { Apply(event); });
                } else if (a_event->opening && name == RE::HUDMenu::MENU_NAME) {
                    SKSE::GetTaskInterface()->AddTask([] { Apply(Event::kHUDOpen); });
                }
            }
            return RE::BSEventNotifyControl::kContinue;
        }
    };

    void InitializeLogging()
    {
        auto path = SKSE::log::log_directory();
        if (!path) {
            return;
        }
        *path /= "NoCompassInDialogue.log";
        auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(path->string(), true);
        spdlog::set_default_logger(std::make_shared<spdlog::logger>("global", std::move(sink)));
        spdlog::flush_on(spdlog::level::info);
    }

    void OnSKSEMessage(SKSE::MessagingInterface::Message* a_message)
    {
        if (a_message->type == SKSE::MessagingInterface::kDataLoaded) {
            static MenuSink sink;
            RE::UI::GetSingleton()->AddEventSink(&sink);
            SKSE::log::info("Ready");
        }
    }
}

SKSEPluginLoad(const SKSE::LoadInterface* a_skse)
{
    InitializeLogging();
    SKSE::Init(a_skse);
    return SKSE::GetMessagingInterface()->RegisterListener(OnSKSEMessage);
}

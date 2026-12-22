#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>
#include <spdlog/sinks/basic_file_sink.h>

#include <memory>
#include <string_view>

namespace
{
    constexpr auto kHolder = "_root.HUDMovieBaseInstance.CompassShoutMeterHolder";
    constexpr auto kHolderVisible = "_root.HUDMovieBaseInstance.CompassShoutMeterHolder._visible";
    constexpr auto kMode = "DialogueMode";

    // HUDMenu.as shows an element in a HUD mode only if it has a property named after that mode:
    //     HudElements[i]._visible = HudElements[i].hasOwnProperty(newHUDMode);
    // Deleting the compass' DialogueMode property makes the HUD itself hide it and bring it back.
    void RemoveDialogueMode()
    {
        const auto ui = RE::UI::GetSingleton();
        const auto hud = ui ? ui->GetMenu(RE::HUDMenu::MENU_NAME) : nullptr;
        if (!hud || !hud->uiMovie) {
            return;
        }

        const bool   inDialogue = ui->IsMenuOpen(RE::DialogueMenu::MENU_NAME);
        RE::GFxValue holder;
        if (!hud->uiMovie->GetVariable(&holder, kHolder) || !holder.IsObject()) {
            // Expected right after the HUD opens (movie not initialised yet); in dialogue it means an unknown HUD layout.
            if (inDialogue) {
                SKSE::log::warn("{} not found, this HUD is not supported", kHolder);
            }
            return;
        }
        if (!holder.HasMember(kMode)) {
            return;  // already removed, or this HUD never had it
        }

        holder.DeleteMember(kMode);
        SKSE::log::info("Compass DialogueMode removed: {}", !holder.HasMember(kMode));

        // The HUD may have switched to DialogueMode before we got here. Its next mode change resets _visible.
        if (inDialogue) {
            hud->uiMovie->SetVariable(kHolderVisible, RE::GFxValue(false), RE::GFxMovie::SetVarType::kNormal);
        }
    }

    class MenuSink final : public RE::BSTEventSink<RE::MenuOpenCloseEvent>
    {
    public:
        RE::BSEventNotifyControl ProcessEvent(
            const RE::MenuOpenCloseEvent* a_event,
            RE::BSTEventSource<RE::MenuOpenCloseEvent>*) override
        {
            if (a_event && a_event->opening) {
                const std::string_view name = a_event->menuName.c_str();
                if (name == RE::HUDMenu::MENU_NAME || name == RE::DialogueMenu::MENU_NAME) {
                    SKSE::GetTaskInterface()->AddTask(RemoveDialogueMode);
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

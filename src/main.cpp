#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <array>
#include <random>

using namespace geode::prelude;

namespace {
    bool s_messageShownThisAttempt = false;

    constexpr std::array<char const*, 12> s_messages = {
        "T'as essaye de ne pas mourir ?",
        "Encore ? Serieusement ?",
        "A mon epoque, on finissait les niveaux.",
        "Eteins cet ordinateur.",
        "Tu sais qu'il y a une vie dehors ?",
        "C'est comme ca que tu comptes battre ton demon ?",
        "Une autre tentative... quelle surprise.",
        "Tu veux pas plutot ranger ta chambre ?",
        "Le niveau ne va pas se finir tout seul.",
        "J'espere que tes devoirs sont faits.",
        "On appelle ca progresser, normalement.",
        "Bon. On recommence. Encore."
    };

    char const* randomMessage() {
        static std::mt19937 engine{ std::random_device{}() };
        std::uniform_int_distribution<std::size_t> distribution(0, s_messages.size() - 1);
        return s_messages[distribution(engine)];
    }
}

class $modify(DadModePlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        // Only display a message for the main player, once per attempt.
        bool shouldShowMessage =
            player == m_player1 &&
            player != nullptr &&
            !player->m_isDead &&
            !s_messageShownThisAttempt;

        PlayLayer::destroyPlayer(player, object);

        if (shouldShowMessage) {
            s_messageShownThisAttempt = true;
            auto message = randomMessage();

            Loader::get()->queueInMainThread([message] {
                Notification::create(
                    message,
                    NotificationIcon::Info,
                    2.5f
                )->show();
            });
        }
    }

    void resetLevel() {
        s_messageShownThisAttempt = false;
        PlayLayer::resetLevel();
    }

    void onQuit() {
        s_messageShownThisAttempt = false;
        PlayLayer::onQuit();
    }
};

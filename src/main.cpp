#include <Geode/Geode.hpp>
#include <array>
#include <random>

using namespace geode::prelude;

namespace {
    constexpr std::array<char const*, 12> messages = {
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

    std::mt19937& randomEngine() {
        static std::mt19937 engine(std::random_device{}());
        return engine;
    }

    char const* randomMessage() {
        std::uniform_int_distribution<std::size_t> distribution(0, messages.size() - 1);
        return messages[distribution(randomEngine())];
    }
}

class $modify(DadModePlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        bool isMainPlayer = player == m_player1;

        PlayLayer::destroyPlayer(player, object);

        if (isMainPlayer) {
            Notification::create(
                randomMessage(),
                NotificationIcon::Info,
                2.5f
            )->show();
        }
    }
};

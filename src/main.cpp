#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GameOverLayer.hpp>

#include <array>
#include <random>
#include <string>

using namespace geode::prelude;

namespace {
    bool s_messageShownThisAttempt = false;
    std::string s_pendingMessage;

    constexpr std::array<char const*, 100> s_messages = {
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
        "Bon. On recommence. Encore.",
        "Tu joues ou tu testes l'ecran de mort ?",
        "Le clavier n'a rien fait, lui.",
        "C'etait presque impressionnant. Presque.",
        "Tu veux une pause et un gouter ?",
        "Meme le chat ferait mieux.",
        "Tu as pense a lire la notice ?",
        "Ce niveau commence a te connaitre.",
        "Papa avait dit une derniere tentative.",
        "Une derniere, mais la vraie cette fois.",
        "Tu collectionnes les morts ou quoi ?",
        "Le sol etait pourtant juste en dessous.",
        "Concentre-toi, champion.",
        "Tu as oublie de sauter, non ?",
        "C'est le moment de respirer un bon coup.",
        "Le niveau gagne encore. Suspect.",
        "Je vais finir par connaitre ce niveau par coeur.",
        "Tu peux aussi essayer de survivre.",
        "La prochaine sera la bonne. Peut-etre.",
        "Tu as verifie que la touche fonctionne ?",
        "Meme ton ombre a esquive celle-la.",
        "Tu voulais visiter l'ecran de mort ?",
        "C'est une strategie tres originale.",
        "Tu fais expres pour battre un record ?",
        "On avait dit sans toucher les pics.",
        "Le cube merite des vacances.",
        "Tu devrais demander conseil au tapis.",
        "Je crois que le niveau ne t'aime pas.",
        "Encore un peu et tu connais le debut par coeur.",
        "Le talent, c'est aussi savoir recommencer.",
        "Tu as vu la scie ? Elle t'a vu aussi.",
        "Un petit saut aurait suffi.",
        "Tu as rate le rendez-vous avec le portail.",
        "Le timing, ca se travaille.",
        "On ne peut pas accuser le lag a chaque fois.",
        "C'etait voulu ou on s'inquiete ?",
        "Tes devoirs attendent toujours.",
        "Tu as range ta chambre au moins ?",
        "Le diner sera froid a ce rythme.",
        "Tu peux poser la souris deux secondes.",
        "Papa croit en toi. Le niveau, moins.",
        "Tu as encore oublie de regarder devant.",
        "Le bouton saut n'est pas decoratif.",
        "Un peu de patience, jeune padawan.",
        "Tu vas finir par user la touche echap.",
        "Ce niveau est devenu ton deuxieme domicile.",
        "Tu connais le mot 'prudence' ?",
        "Le prochain essai, sans panique.",
        "Il faut laisser les pics tranquilles.",
        "Tu as saute beaucoup trop tot.",
        "Tu as saute beaucoup trop tard.",
        "Le rythme est ton ami. Ecoute-le.",
        "On dirait une petite erreur de parcours.",
        "C'est une mauvaise journee pour les cubes.",
        "Le checkpoint n'est pas une legende.",
        "Tu veux que je t'imprime une carte ?",
        "Tu as oublie de tourner a gauche. Ah non.",
        "Ce n'etait pas le bon moment pour cligner des yeux.",
        "La gravite te passe le bonjour.",
        "Tu as fait connaissance avec un obstacle.",
        "Allez, on se remet en selle.",
        "Tu peux le faire, mais pas en foncant partout.",
        "Le niveau n'a pas bouge. Toi si.",
        "Cette tentative restera entre nous.",
        "Je vais faire semblant de n'avoir rien vu.",
        "Tu as confondu saut et decoration.",
        "Un peu plus de calme, s'il te plait.",
        "Tu connais la suite : on recommence.",
        "Ton cube demande une reunion.",
        "Le pauvre portail n'a rien demande.",
        "La prochaine fois, regarde les timings.",
        "Tu as laisse passer une petite occasion.",
        "Ce pic avait l'air tres accueillant.",
        "Tu progresses... dans l'ecran de mort.",
        "Une performance pleine d'emotions.",
        "Le niveau te fait encore des blagues.",
        "Tu peux aussi essayer la methode facile : survivre.",
        "Le mode papa est decu, mais patient.",
        "Je t'avais dit de faire attention.",
        "Il reste encore beaucoup de tentatives.",
        "On ne baisse pas les bras pour un petit pic.",
        "Tu as le droit de faire une pause.",
        "Allez, montre-lui qui commande.",
        "Le prochain essai sera plus propre.",
        "Tu vas y arriver. Mais pas en dormant.",
        "C'est reparti pour un tour.",
        "Et si on essayait de ne pas mourir ?",
        "Fin de la lecon. Retour au niveau."
    };

    char const* randomMessage() {
        static std::mt19937 engine{ std::random_device{}() };
        std::uniform_int_distribution<std::size_t> distribution(0, s_messages.size() - 1);
        return s_messages[distribution(engine)];
    }
}

class $modify(DadModePlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        bool shouldSetMessage =
            player == m_player1 &&
            player != nullptr &&
            !player->m_isDead &&
            !s_messageShownThisAttempt;

        PlayLayer::destroyPlayer(player, object);

        if (shouldSetMessage) {
            s_messageShownThisAttempt = true;
            s_pendingMessage = randomMessage();
        }
    }

    void resetLevel() {
        s_messageShownThisAttempt = false;
        s_pendingMessage.clear();
        PlayLayer::resetLevel();
    }

    void onQuit() {
        s_messageShownThisAttempt = false;
        s_pendingMessage.clear();
        PlayLayer::onQuit();
    }
};

class $modify(DadModeGameOverLayer, GameOverLayer) {
    bool init() {
        if (!GameOverLayer::init())
            return false;

        if (!s_pendingMessage.empty()) {
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            auto label = CCLabelBMFont::create(s_pendingMessage.c_str(), "bigFont.fnt");

            if (label) {
                label->setAnchorPoint({ 0.5f, 0.5f });
                label->setScale(0.45f);
                label->setPosition({ winSize.width / 2.f, winSize.height * 0.68f });
                label->setZOrder(1000);
                this->addChild(label);
            }

            s_pendingMessage.clear();
        }

        return true;
    }
};

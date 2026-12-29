#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <array>
#include <random>
#include <string>

using namespace geode::prelude;

namespace {
    bool s_messageShownThisAttempt = false;

    constexpr std::array<char const*, 100> s_messages = {
        "Encore un pixel et c'etait bon. Enfin presque.",
        "Le pic n'a meme pas eu besoin de bouger.",
        "Tu joues au demon ou au simulateur de cimetiere ?",
        "Le bouton sauter, c'est pas une option.",
        "J'espere que t'es meilleur en maths qu'en timings.",
        "Tu viens de te faire battre par un triangle.",
        "Le niveau t'a vu arriver, il a rigole.",
        "On va appeler ca une tentative d'echauffement.",
        "Arrete de donner des calins aux pics.",
        "Ton cube a demande un autre pilote.",
        "Le skill est parti chercher du pain.",
        "Tu voulais verifier si le sol etait solide ?",
        "Belle tentative. Mauvaise fin.",
        "Le pic : 1. Toi : toujours 0.",
        "Ca passe dans ta tete, mais pas dans le jeu.",
        "Tu joues avec les yeux ouverts ?",
        "Le niveau n'est pas responsable de tes choix.",
        "Tu viens de perdre un debat contre un obstacle.",
        "Le prochain essai, utilise ton cerveau aussi.",
        "J'ai vu des escargots avec un meilleur timing.",
        "Tu peux cliquer AVANT de mourir, parfois.",
        "Ton cube merite des excuses.",
        "Encore une mort offerte par la maison.",
        "Ce n'est pas un niveau, c'est ton proprietaire.",
        "Le pic t'a mis un vent.",
        "Tu fais expres ou c'est une feature ?",
        "Le skill issue vient de frapper.",
        "On dirait un tuto sur comment perdre.",
        "Le niveau est facile. Pour quelqu'un d'autre.",
        "Tu connais le concept de survivre ?",
        "Tu viens de rater un obstacle immobile.",
        "Le cube a ferme les yeux au mauvais moment.",
        "Joli saut. Dommage qu'il n'ait servi a rien.",
        "Tu as confondu le portail avec un mur.",
        "Le timing etait dans la piece avec toi.",
        "Un jour, tu finiras le debut.",
        "Tu fais du tourisme dans les hitboxes ?",
        "Ce run etait sponsorise par les pics.",
        "Essaie de ne pas paniquer au prochain.",
        "Ton clavier demande une pause.",
        "Tu viens de te faire outplay par de la geometrie.",
        "Le niveau a meme pas force.",
        "On a perdu le cube. Encore.",
        "Cette mort etait-elle vraiment necessaire ?",
        "Tu viens de donner un point gratuit au niveau.",
        "Le bouton saut est toujours au meme endroit.",
        "Ton cerveau a pris une frame de retard.",
        "Tu vises les obstacles ou tu les collectionnes ?",
        "Le pic t'a reconnu. Il t'attendait.",
        "Ce n'etait pas le bon portail, champion.",
        "Tu as saute comme si tu avais un rendez-vous.",
        "Tu as attendu le dernier moment. Trop dernier.",
        "Un timing douteux, comme d'habitude.",
        "Le niveau te remercie pour cette livraison.",
        "Tu viens de te faire supprimer par un triangle.",
        "Le cube a besoin d'un nouveau contrat.",
        "Ca, c'etait une decision.",
        "Je note : eviter cet obstacle la prochaine fois.",
        "Le prochain essai sera peut-etre legal.",
        "Tu peux respirer. Et regarder l'ecran.",
        "Le niveau a gagne sans meme transpirer.",
        "Ton run vient de quitter le serveur.",
        "Tu viens de speedrun l'ecran de mort.",
        "Le pic a fait un perfect.",
        "Tu as touche le mauvais pixel, apparemment.",
        "Tu joues en mode aimant a pics ?",
        "Le cube a fait une sieste en plein saut.",
        "Tu as rate le timing de trois generations.",
        "Le niveau est toujours la. Toi, moins.",
        "Tu viens de transformer un saut en catastrophe.",
        "Ca va, tu connais le bouton recommencer.",
        "Encore une preuve que les pics sont dangereux.",
        "Le niveau n'a pas de pitie. Moi non plus.",
        "Le cube veut parler a ton responsable.",
        "Tu as joue la confiance. Le pic a joue la precision.",
        "Le skill a quitte la conversation.",
        "Tu as rate un obstacle qui ne bouge meme pas.",
        "Tu viens de faire un don de tentative.",
        "Ce run etait court, mais intense.",
        "Tu as pris le raccourci vers l'ecran de mort.",
        "Le niveau t'a mis en silencieux.",
        "Tu peux pas esquiver les obstacles avec des excuses.",
        "Le cube a demande un remboursement.",
        "Tu viens de perdre contre un decor pointu.",
        "On etait si proches. Enfin, pas vraiment.",
        "Tu as oublie que la gravite existait.",
        "Le portail n'allait pas venir te chercher.",
        "Tu as joue comme si tu avais 300 FPS de retard.",
        "Le pic a gagne le duel. Encore.",
        "Ca manque legerement de survie.",
        "Tu peux faire mieux. C'est pas difficile.",
        "Tu as mis toute ton energie dans le mauvais saut.",
        "Le niveau a encore choisi la violence.",
        "Ce n'est pas une run, c'est une visite guidee.",
        "Ton cube vient de poser sa demission.",
        "Tu as rate le rendez-vous avec la victoire.",
        "Le debut te connait par ton prenom.",
        "Tu viens de nourrir le compteur de morts.",
        "Allez, une autre. Et cette fois, vise la sortie.",
        "Le prochain essai : moins de pics, plus de cerveau."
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

            auto winSize = CCDirector::sharedDirector()->getWinSize();
            auto label = CCLabelBMFont::create(randomMessage(), "bigFont.fnt");

            if (label) {
                label->setAnchorPoint({ 0.5f, 0.5f });
                label->setScale(0.45f);
                label->setPosition({ winSize.width / 2.f, winSize.height * 0.68f });
                this->addChild(label, 1000);
                label->runAction(CCSequence::create(
                    CCDelayTime::create(2.0f),
                    CCFadeOut::create(0.35f),
                    CCRemoveSelf::create(),
                    nullptr
                ));
            }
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


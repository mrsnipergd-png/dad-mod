#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <array>
#include <random>
#include <string>

using namespace geode::prelude;

namespace {
    bool s_messageShownThisAttempt = false;

    constexpr std::array<char const*, 50> s_messages_fr = {
        "À mon époque, les cubes savaient survivre.",
        "Encore mort ? Tu collectionnes les écrans de mort ?",
        "J'ai vu des patates avec de meilleurs réflexes.",
        "Ton cube demande à changer de propriétaire.",
        "Tu joues avec les pieds ? Respecte au moins tes pieds.",
        "Tu viens de perdre contre un triangle. Un triangle.",
        "Le pic n'a même pas bougé. Il t'attendait.",
        "Ton talent est parti acheter du lait. Il revient pas.",
        "Tu veux que je t'apprenne à appuyer sur espace ?",
        "Ton run a duré moins longtemps que mon café.",
        "Tu as le droit de réfléchir avant de cliquer.",
        "J'ai vu des escargots avec de meilleurs timings.",
        "Le niveau est facile. Pour les autres.",
        "Tu joues à Geometry Dash ou à Trouve le mur ?",
        "Ton clavier mérite de meilleures mains.",
        "Tu viens de speedrun la honte.",
        "Le pic a gagné sans transpirer.",
        "À ce rythme, tu finiras en 2047.",
        "Tu as raté un obstacle qui ne bouge même pas.",
        "Ton cube veut parler à un avocat.",
        "Le skill issue est particulièrement violent aujourd'hui.",
        "Tu veux une chaise ? Tu vas rester longtemps ici.",
        "Tu viens d'offrir une tentative au niveau. Très généreux.",
        "Le bouton saut n'est pas un élément décoratif.",
        "J'ai connu des grille-pains plus réactifs.",
        "Tu as confondu le portail avec un mur, champion.",
        "Tu as autant de précision qu'une horloge fondue.",
        "Le niveau t'a roulé dessus et a continué sa route.",
        "Ton cerveau était en chargement pendant ce saut ?",
        "Le pic demande si tu peux revenir demain.",
        "Tu fais du bénévolat pour le compteur de morts ?",
        "Ton cube a posé sa démission. Je comprends.",
        "Je t'aurais donné un conseil, mais tu l'aurais raté.",
        "Tu as transformé un clic en catastrophe.",
        "Tu devrais mettre « mort au premier pic » sur ton CV.",
        "Ton run était court, la honte est éternelle.",
        "Tu as sauté comme si le sol était en feu. Raté.",
        "Tu as perdu un duel contre un carré. Magnifique.",
        "Le niveau n'est pas trop dur, c'est toi qui es trop confiant.",
        "Ton timing est sponsorisé par la SNCB.",
        "Tu joues en mode papa est déçu.",
        "J'ai vu des meubles avec plus de réflexes.",
        "Tu as encore choisi l'option mourir. Original.",
        "Ton cube a plus de stabilité que ta concentration.",
        "Tu peux recommencer, mais branche ton cerveau cette fois.",
        "Le pic a demandé une augmentation après t'avoir vu jouer.",
        "Tu es la raison pour laquelle on met des spikes partout.",
        "Tu as réussi à rendre le début difficile. Impressionnant.",
        "Le practice mode commence à s'inquiéter pour toi.",
        "Allez, une autre tentative. Essaie de ne pas être nul."
    };

    constexpr std::array<char const*, 50> s_messages_en = {
        "Back in my day, cubes knew how to survive.",
        "Dead again? Collecting death screens now?",
        "I've seen potatoes with better reflexes.",
        "Your cube wants a new owner.",
        "Playing with your feet? At least respect your feet.",
        "You just lost to a triangle. A triangle.",
        "The spike didn't even move. It was waiting for you.",
        "Your skill went out for milk. It's not coming back.",
        "Want me to teach you how to press space?",
        "Your run lasted less than my coffee break.",
        "You are allowed to think before clicking.",
        "I've seen snails with better timing.",
        "The level is easy. For everyone else.",
        "Are you playing Geometry Dash or Find the Wall?",
        "Your keyboard deserves better hands.",
        "You just speedran embarrassment.",
        "The spike won without breaking a sweat.",
        "At this rate, you'll beat it in 2047.",
        "You missed an obstacle that doesn't even move.",
        "Your cube wants to speak to a lawyer.",
        "That skill issue is especially bad today.",
        "Need a chair? You'll be here for a while.",
        "You just donated an attempt. Very generous.",
        "The jump button isn't decoration, you know.",
        "I've met toasters with faster reactions.",
        "You confused the portal with a wall, champ.",
        "Your accuracy is that of a melted clock.",
        "The level ran you over and kept going.",
        "Was your brain loading during that jump?",
        "The spike asked if you could come back tomorrow.",
        "Volunteering for the death counter again?",
        "Your cube resigned. Honestly, fair.",
        "I'd give you advice, but you'd probably miss it.",
        "You turned one click into a disaster.",
        "Put 'died at the first spike' on your resume.",
        "Your run was short. The shame is forever.",
        "You jumped like the floor was on fire. It wasn't.",
        "You lost a duel to a square. Beautiful.",
        "The level isn't too hard. You're too confident.",
        "Your timing is sponsored by delayed trains.",
        "You're playing on Dad Is Disappointed mode.",
        "I've seen furniture with better reflexes.",
        "You picked the dying option again. Original.",
        "Your cube has more stability than your focus.",
        "Try again, but turn your brain on this time.",
        "The spike wants a raise after watching you play.",
        "You're why levels put spikes everywhere.",
        "You made the first part look hard. Impressive.",
        "Practice mode is starting to worry about you.",
        "Go again. Try not to be terrible this time."
    };

    char const* randomMessage() {
        static std::mt19937 engine{ std::random_device{}() };
        std::uniform_int_distribution<std::size_t> distribution(0, 49);
        auto index = distribution(engine);
        auto english = Mod::get()->getSettingValue<std::string>("language") == "en";
        return english ? s_messages_en[index] : s_messages_fr[index];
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


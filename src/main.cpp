#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <array>
#include <random>
#include <string>

using namespace geode::prelude;

namespace {
    bool s_messageShownThisAttempt = false;

    constexpr std::array<char const*, 100> s_messages_fr = {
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
        "Allez, une autre tentative. Essaie de ne pas être nul.",
        "Tu as moins de réflexes qu'un modem de 2003.",
        "Ton cube a demandé l'asile politique.",
        "Tu rates même les endroits où il ne faut rien faire.",
        "Si la honte donnait des étoiles, tu serais vérifié.",
        "Le niveau vient de porter plainte pour harcèlement.",
        "Tu as le charisme d'un écran de chargement.",
        "Ton cerveau a clairement oublié de lancer le jeu.",
        "Tu pourrais perdre à pile ou face contre une pièce truquée.",
        "Tu viens de te faire battre par de la décoration pointue.",
        "Tu as autant de contrôle qu'un caddie sans roues.",
        "Le niveau t'a mis une raclée en restant AFK.",
        "Tu as cliqué avec la confiance d'un pro et le résultat d'une patate.",
        "Ton cube veut être adopté par un joueur compétent.",
        "Le seul truc que tu perfect, c'est le game over.",
        "Tu fais passer le mode démon pour un tutoriel.",
        "Tu as raté le saut avec une précision chirurgicale.",
        "Ton skill est tellement bas qu'il faut creuser pour le trouver.",
        "Tu es un danger public pour les cubes.",
        "Les pics ont créé un fan club en ton honneur.",
        "Tu joues comme si ton écran était éteint.",
        "Tu as plus de morts que de neurones en réunion.",
        "Ton meilleur run, c'est celui où tu fermes le jeu.",
        "Tu es la raison pour laquelle on explique comment sauter.",
        "Tu viens de te faire contrôler par un pixel.",
        "Tu pourrais rater une porte ouverte.",
        "Ton cube a demandé un changement de carrière.",
        "Tu es tellement lent que le niveau t'attend par politesse.",
        "Tu n'as pas un skill issue, tu as un skill abonnement résilié.",
        "Le niveau est désolé. Il ne savait pas que tu étais si fragile.",
        "Tu joues comme une calculatrice sans piles.",
        "Tu as raté le timing et la dignité dans la même frame.",
        "Tu es un monument historique de la défaite.",
        "Ton clavier veut être placé sous protection des témoins.",
        "Tu viens d'inventer une nouvelle façon de perdre.",
        "Le cube a demandé à parler au directeur.",
        "Tu as moins de précision qu'un GPS dans un tunnel.",
        "Tu fais tellement de cadeaux au niveau qu'il va t'inviter à Noël.",
        "Tu es la seule personne qui rend un auto-clicker impressionnant.",
        "Tu viens de faire une démonstration de nullité en haute définition.",
        "Le niveau a désactivé son intelligence artificielle pour équilibrer.",
        "Ton cerveau a pris une pause sans prévenir.",
        "Tu as l'air de jouer avec une connexion en morse.",
        "Tu pourrais te faire battre par le bouton pause.",
        "Ton record personnel, c'est de décevoir plus vite.",
        "Tu es tellement mauvais que même le replay refuse de regarder.",
        "Tu as transformé une ligne droite en obstacle extrême.",
        "Ton cube a demandé une pension alimentaire.",
        "Tu as raté le passage et l'occasion de te taire.",
        "Tu es le seul vrai démon de ce niveau : le démon de l'échec.",
        "Papa a vu ça. Il a éteint le Wi-Fi."
    };

    constexpr std::array<char const*, 100> s_messages_en = {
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
        "Go again. Try not to be terrible this time.",
        "You have fewer reflexes than a 2003 modem.",
        "Your cube just applied for political asylum.",
        "You even fail at the parts where you do nothing.",
        "If shame gave stars, you'd be verified.",
        "The level is filing a harassment complaint.",
        "You have the charisma of a loading screen.",
        "Your brain clearly forgot to launch the game.",
        "You could lose a coin toss against a rigged coin.",
        "You just got beaten by pointy decoration.",
        "You have less control than a shopping cart with no wheels.",
        "The level destroyed you while AFK.",
        "You clicked with pro confidence and potato results.",
        "Your cube wants to be adopted by a competent player.",
        "The only thing you perfect is the game over screen.",
        "You make demon mode look like a tutorial.",
        "You missed that jump with surgical precision.",
        "Your skill is so low we need to dig to find it.",
        "You're a public safety hazard for cubes.",
        "The spikes made a fan club in your honor.",
        "You play like your monitor is turned off.",
        "You have more deaths than brain cells in a meeting.",
        "Your best run is the one where you close the game.",
        "You're why games explain how to jump.",
        "You just got controlled by a single pixel.",
        "You could miss an open door.",
        "Your cube requested a career change.",
        "You're so slow the level waits out of politeness.",
        "You don't have a skill issue; your skill subscription expired.",
        "The level is sorry. It didn't know you were this fragile.",
        "You play like a calculator with no batteries.",
        "You missed the timing and your dignity in the same frame.",
        "You're a historical monument to failure.",
        "Your keyboard wants witness protection.",
        "You just invented a brand-new way to lose.",
        "Your cube wants to speak to the manager.",
        "You have less accuracy than GPS in a tunnel.",
        "You give the level so many gifts it'll invite you for Christmas.",
        "You're the only person who makes an autoclicker look impressive.",
        "You just demonstrated incompetence in high definition.",
        "The level disabled its AI to make things fair.",
        "Your brain took a break without telling you.",
        "You look like you're playing through Morse code.",
        "You could lose to the pause button.",
        "Your personal best is disappointing people faster.",
        "You're so bad even the replay refuses to watch.",
        "You turned a straight line into an extreme demon.",
        "Your cube requested child support.",
        "You missed the passage and the chance to shut up.",
        "You're the real demon here: the demon of failure.",
        "Your dad saw that and turned off the Wi-Fi."
    };

    char const* randomMessage() {
        static std::mt19937 engine{ std::random_device{}() };
        std::uniform_int_distribution<std::size_t> distribution(0, 99);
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


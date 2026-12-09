
#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/utils/NodeIDs.hpp>

#include <algorithm>
#include <string>
#include <vector>

using namespace geode::prelude;

namespace {
    void applyHideSetting(
        CCNode* menu,
        char const* buttonID,
        char const* settingID
    ) {
        if (!menu) return;

        auto button = menu->getChildByID(buttonID);
        if (!button) return;

        bool hidden =
            Mod::get()->getSettingValue<bool>(settingID);

        button->setVisible(!hidden);

        if (auto item = typeinfo_cast<CCMenuItem*>(button)) {
            item->setEnabled(!hidden);
        }
    }

    void compactMenu(
        CCNode* menu,
        std::vector<std::string> const& buttonIDs
    ) {
        if (!menu) return;

        std::vector<std::pair<CCNode*, CCPoint>> buttons;

        // Guardar las posiciones originales de TODOS los botones.
        for (auto const& id : buttonIDs) {
            auto button = menu->getChildByID(id);

            if (button) {
                buttons.push_back({
                    button,
                    button->getPosition()
                });
            }
        }

        // Ordenar de arriba hacia abajo.
        std::sort(
            buttons.begin(),
            buttons.end(),
            [](auto const& a, auto const& b) {
                return a.second.y > b.second.y;
            }
        );

        // Guardar todas las posiciones originales.
        std::vector<CCPoint> positions;

        for (auto const& entry : buttons) {
            positions.push_back(entry.second);
        }

        // Colocar los botones visibles en las posiciones superiores.
        size_t positionIndex = 0;

        for (auto const& entry : buttons) {
            if (!entry.first->isVisible()) {
                continue;
            }

            if (positionIndex < positions.size()) {
                entry.first->setPosition(
                    positions[positionIndex]
                );

                positionIndex++;
            }
        }
    }
}

class $modify(HidePauseMenuButtons, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        NodeIDs::provideFor(this);

        auto mainLayer = this->getChildByID("main-layer");
        if (!mainLayer) return;

        auto leftMenu =
            mainLayer->getChildByID("left-button-menu");

        auto rightMenu =
            mainLayer->getChildByID("right-button-menu");

        // MODO NORMAL
        applyHideSetting(
            leftMenu,
            "death-tracker-button",
            "hide-left-skull"
        );

        applyHideSetting(
            leftMenu,
            "death-markers-button",
            "hide-left-x"
        );

        applyHideSetting(
            leftMenu,
            "comments-button",
            "hide-left-chat"
        );

        applyHideSetting(
            leftMenu,
            "quests-button",
            "hide-left-scroll"
        );

        applyHideSetting(
            rightMenu,
            "hide-pause-menu-button",
            "hide-right-eye"
        );

        // MODO PRÁCTICA
        applyHideSetting(
            rightMenu,
            "practice-ui-button",
            "hide-practice-opacity"
        );

        // MODO EDITOR
        applyHideSetting(
            rightMenu,
            "speed-modifier-button",
            "hide-editor-speed-modifier"
        );

        applyHideSetting(
            leftMenu,
            "ignore-damage-button",
            "hide-ignore-damage"
        );

        // SETTINGS: visible por defecto.
        applyHideSetting(
            rightMenu,
            "options-button",
            "hide-options"
        );

        // RECOLOCAR LOS BOTONES VISIBLES.
        compactMenu(
            leftMenu,
            {
                "death-tracker-button",
                "death-markers-button",
                "comments-button",
                "quests-button",
                "ignore-damage-button"
            }
        );

        compactMenu(
            rightMenu,
            {
                "hide-pause-menu-button",
                "practice-ui-button",
                "speed-modifier-button"
            }
        );
    }
};

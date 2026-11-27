/*
 * AUI Framework - Declarative UI toolkit for modern C++20
 * Copyright (C) 2020-2026 Alex2772 and Contributors
 *
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <AUI/Platform/Entry.h>
#include <AUI/Platform/AWindow.h>
#include <AUI/Util/UIBuildingHelpers.h>
#include <algorithm>
#include <memory>
#include <utility>
#include "AUI/ASS/Property/BackgroundSolid.h"
#include "AUI/ASS/Property/Border.h"
#include "AUI/ASS/Property/BorderRadius.h"
#include "AUI/ASS/Property/Expanding.h"
#include "AUI/ASS/Property/FixedSize.h"
#include "AUI/ASS/Property/FontSize.h"
#include "AUI/ASS/Property/MaxSize.h"
#include "AUI/ASS/Property/Padding.h"
#include "AUI/ASS/Selector/class_of.h"
#include "AUI/ASS/Selector/type_of.h"
#include "AUI/Common/AColor.h"
#include "AUI/Common/AObject.h"
#include "AUI/Common/AProperty.h"
#include "AUI/Common/APropertyPrecomputed.h"
#include "AUI/Common/AString.h"
#include "AUI/Enum/ATextAlign.h"
#include "AUI/Logging/ALogger.h"
#include "AUI/View/AButton.h"
#include "AUI/View/ALabel.h"
#include "AUI/View/ASpacerExpanding.h"
#include "glm/fwd.hpp"

using namespace ass;
using namespace declarative;

template <typename... Views>
_<AView> browserPanel(AString&& name, Views&&... views) {
    return Vertical(Label { std::move(name) } << "BrowserHeader", std::forward<Views>(views)...)
           << "BrowserPanel" << "Panel";
}

AUI_ENTRY {
    auto window = _new<AWindow>("File browser", 300_dp, 100_dp);
    auto dragResolution = std::make_shared<int>(1000);
    auto dragStartPos = std::make_shared<int>(-1); // -1 = didn't start
    auto expandingCoef = std::make_shared<AProperty<int>>(0);
    auto dragArea = Button { .content = Label { "<\n>" } } << "DragArea";
    dragArea->connect(dragArea->pressed, [=]() { *dragStartPos = window->getMousePos().x; });
    dragArea->connect(dragArea->released, [=]() { *dragStartPos = -1;});
    auto leftPanel = browserPanel("Left Panel", SpacerExpanding {}) AUI_OVERRIDE_STYLE { Expanding {} };
    auto rightPanel = browserPanel("Right Panel", SpacerExpanding {}) AUI_OVERRIDE_STYLE { Expanding {} };
    window->connect(window->mouseMove, [=](glm::ivec2 pos) {
        if (*dragStartPos != -1) {
            *expandingCoef = std::clamp((float) (*dragStartPos - pos.x) / dragArea->getParent()->getSize().x, -0.5f, 0.5f) * *dragResolution;
            ALogger::info("FileBrowser") << *expandingCoef;
            leftPanel->setExpanding(*dragResolution/2 - *expandingCoef);
            rightPanel->setExpanding(*dragResolution/2 + *expandingCoef);
        }
    });
    window->setContents(
        Vertical { Style {
          { c { "BrowserHeader" }, ATextAlign::CENTER, Expanding { 1, 0 } },
          { c { "FileDetails" }, Expanding { 1, 0 } },
          { c { "DragArea" }, Margin { 8_px, 0_px }, FixedSize { 16_px, {} }, Expanding { 0, 1 }, BorderRadius { 4_px },
            Border { 2_px, AColor { "#000" } } },
          { c { "Panel" }, BackgroundSolid { AColor { "#B0F2BA" } }, Padding { 8_px }, Margin { 8_px },
            BorderRadius { 8_px }, Border { 2_px, AColor { "#000" } } },
          { t<ALabel> {}, FontSize { 12_pt } } }(
            { Horizontal { leftPanel, dragArea, rightPanel } AUI_OVERRIDE_STYLE { Expanding {} },
              Horizontal { Label { "Select a file" } } << "FileDetails" << "Panel" }) } AUI_OVERRIDE_STYLE { Expanding {}, BackgroundSolid { AColor { "#A4D7FE" } } });
    window->show();
    return 0;
}

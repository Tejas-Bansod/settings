// SPDX-FileCopyrightText: 2026 Cutefish OS Contributors
// SPDX-License-Identifier: BSD-3-Clause

#include "base/i18n.h"
#include "pages/ai/aisettings.h"
#include "ui/label.h"
#include "ui/layout.h"
#include "ui/switch.h"
#include "widgets/card.h"
#include "widgets/listrow.h"
#include "widgets/sections.h"
#include "window/page.h"
#include "window/pagelist.h"

namespace settings {
namespace {

using namespace cutefish::ui;
using cutefish::base::tr;

class AiPage : public Page
{
public:
    explicit AiPage(SettingsWindow& window)
        : Page(window, tr("AI & EVA"))
    {
        Section* provider = content()->addChild<Section>(tr("Local AI Studio"));
        Card* statusCard = provider->addChild<Card>(Card::Style::List);

        auto* statusRow = statusCard->addChild<ListRow>(tr("Daemon status"));
        m_statusValue = statusRow->addContent<Label>();

        auto* endpointRow = statusCard->addChild<ListRow>(tr("API endpoint"));
        endpointRow->addContent<Label>(m_model.endpointUrl());

        Section* models = content()->addChild<Section>(tr("Model Storage & Defaults"));
        Card* modelsCard = models->addChild<Card>(Card::Style::List);

        auto* dirRow = modelsCard->addChild<ListRow>(tr("Models directory"));
        dirRow->addContent<Label>(m_model.modelsDirectory());

        auto* ctxRow = modelsCard->addChild<ListRow>(tr("Default context length"));
        ctxRow->addContent<Label>(std::to_string(m_model.contextLength()));

        auto* gpuRow = modelsCard->addChild<ListRow>(tr("Default GPU layers"));
        gpuRow->addContent<Label>(std::to_string(m_model.gpuLayers()));

        auto* threadsRow = modelsCard->addChild<ListRow>(tr("CPU threads"));
        threadsRow->addContent<Label>(std::to_string(m_model.threads()));

        Section* eva = content()->addChild<Section>(tr("EVA Agent Permissions"));
        Card* permCard = eva->addChild<Card>(Card::Style::List);

        auto* readOnlyRow = permCard->addChild<ListRow>(tr("Auto-run read-only tools"));
        auto* readOnlySwitch = readOnlyRow->addContent<Switch>();
        readOnlySwitch->setChecked(m_model.autoApproveReadOnly());
        readOnlySwitch->onToggled = [this](bool on) { m_model.setAutoApproveReadOnly(on); };

        auto* sysRow = permCard->addChild<ListRow>(tr("Allow system control without asking"));
        auto* sysSwitch = sysRow->addContent<Switch>();
        sysSwitch->setChecked(m_model.allowSystemControl());
        sysSwitch->onToggled = [this](bool on) { m_model.setAllowSystemControl(on); };

        m_subscription = m_model.changed.connect([this] { update(); });
        update();
    }

private:
    void update()
    {
        if (!m_model.daemonAvailable()) {
            m_statusValue->setText(tr("Offline"));
            return;
        }
        std::string text = m_model.backend().empty() ? tr("Running") : m_model.backend();
        if (!m_model.activeModel().empty())
            text += " (" + m_model.activeModel() + ")";
        m_statusValue->setText(std::move(text));
    }

    AiSettings m_model;
    Label* m_statusValue = nullptr;
    cutefish::base::Signal<>::Subscription m_subscription;
};

static const PageRegistration registration("ai", [](SettingsWindow& window) {
    return std::make_unique<AiPage>(window);
});

} // namespace
} // namespace settings

// SPDX-FileCopyrightText: 2026 Cutefish OS Contributors
// SPDX-License-Identifier: BSD-3-Clause

#include "pages/ai/aisettings.h"

#include "base/dbus.h"
#include "base/paths.h"

using namespace cutefish::base::dbus;

namespace settings {

static constexpr const char* kAiService = "org.cutefish.AIStudio";
static constexpr const char* kAiPath = "/org/cutefish/AIStudio";

AiSettings::AiSettings()
    : m_settings(cutefish::base::paths::cutefishConfig("cutefish-aistudio"))
    , m_daemon(Connection::session(), kAiService, kAiPath, kAiService)
{
    if (Connection* bus = Connection::session()) {
        m_watch = bus->watchName(kAiService, [this](const std::string& owner) {
            m_daemonAvailable = !owner.empty();
            if (m_daemonAvailable)
                reloadDaemon();
            else {
                m_activeModel.clear();
                m_backend.clear();
                changed.emit();
            }
        });
    }

    m_propsMatch = m_daemon.onPropertiesChanged([this](const VariantMap&, const std::vector<std::string>&) {
        reloadDaemon();
    });
}

void AiSettings::reloadDaemon()
{
    m_reloadCall = m_daemon.getAllAsync([this](const Reply& reply) {
        if (const auto props = reply.value<VariantMap>()) {
            if (auto it = props->find("ActiveModel"); it != props->end())
                m_activeModel = it->second.value<std::string>();
            if (auto it = props->find("Backend"); it != props->end())
                m_backend = it->second.value<std::string>();
            changed.emit();
        }
    });
}

std::string AiSettings::modelsDirectory() const
{
    return m_settings.stringValue("modelsDirectory", "~/.local/share/cutefish-aistudio/models");
}

void AiSettings::setModelsDirectory(const std::string& dir)
{
    m_settings.setValue("modelsDirectory", dir);
    m_settings.sync();
    changed.emit();
}

std::string AiSettings::endpointUrl() const
{
    return m_settings.stringValue("endpointUrl", "http://127.0.0.1:11434");
}

void AiSettings::setEndpointUrl(const std::string& url)
{
    m_settings.setValue("endpointUrl", url);
    m_settings.sync();
    changed.emit();
}

bool AiSettings::autoApproveReadOnly() const
{
    return m_settings.boolValue("eva/autoApproveReadOnly", true);
}

void AiSettings::setAutoApproveReadOnly(bool enabled)
{
    m_settings.setValue("eva/autoApproveReadOnly", enabled);
    m_settings.sync();
    changed.emit();
}

bool AiSettings::allowSystemControl() const
{
    return m_settings.boolValue("eva/allowSystemControl", false);
}

void AiSettings::setAllowSystemControl(bool enabled)
{
    m_settings.setValue("eva/allowSystemControl", enabled);
    m_settings.sync();
    changed.emit();
}

std::string AiSettings::defaultLlmModel() const
{
    return m_settings.stringValue("defaults/llmModel", "");
}

void AiSettings::setDefaultLlmModel(const std::string& modelId)
{
    m_settings.setValue("defaults/llmModel", modelId);
    m_settings.sync();
    changed.emit();
}

std::string AiSettings::defaultWhisperModel() const
{
    return m_settings.stringValue("defaults/whisperModel", "");
}

void AiSettings::setDefaultWhisperModel(const std::string& modelId)
{
    m_settings.setValue("defaults/whisperModel", modelId);
    m_settings.sync();
    changed.emit();
}

int AiSettings::contextLength() const
{
    return static_cast<int>(m_settings.intValue("defaults/contextLength", 4096));
}

void AiSettings::setContextLength(int ctx)
{
    m_settings.setValue("defaults/contextLength", ctx);
    m_settings.sync();
    changed.emit();
}

int AiSettings::gpuLayers() const
{
    return static_cast<int>(m_settings.intValue("defaults/gpuLayers", 0));
}

void AiSettings::setGpuLayers(int layers)
{
    m_settings.setValue("defaults/gpuLayers", layers);
    m_settings.sync();
    changed.emit();
}

int AiSettings::threads() const
{
    return static_cast<int>(m_settings.intValue("defaults/threads", 4));
}

void AiSettings::setThreads(int count)
{
    m_settings.setValue("defaults/threads", count);
    m_settings.sync();
    changed.emit();
}

} // namespace settings

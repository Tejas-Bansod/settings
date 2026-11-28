// SPDX-FileCopyrightText: 2026 Cutefish OS Contributors
// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include <string>

#include "base/dbus.h"
#include "base/settings.h"
#include "base/signal.h"

namespace settings {

// Core model for the AI & EVA settings page (UI-free, tested in settings-core).
// Persists local provider/agent preferences and watches org.cutefish.AIStudio.
class AiSettings
{
public:
    AiSettings();

    bool daemonAvailable() const { return m_daemonAvailable; }
    const std::string& activeModel() const { return m_activeModel; }
    const std::string& backend() const { return m_backend; }

    std::string modelsDirectory() const;
    void setModelsDirectory(const std::string& dir);

    std::string endpointUrl() const;
    void setEndpointUrl(const std::string& url);

    bool autoApproveReadOnly() const;
    void setAutoApproveReadOnly(bool enabled);

    bool allowSystemControl() const;
    void setAllowSystemControl(bool enabled);

    std::string defaultLlmModel() const;
    void setDefaultLlmModel(const std::string& modelId);

    std::string defaultWhisperModel() const;
    void setDefaultWhisperModel(const std::string& modelId);

    int contextLength() const;
    void setContextLength(int ctx);

    int gpuLayers() const;
    void setGpuLayers(int layers);

    int threads() const;
    void setThreads(int count);

    cutefish::base::Signal<> changed;

private:
    void reloadDaemon();

    cutefish::base::Settings m_settings;
    cutefish::base::dbus::Proxy m_daemon;
    cutefish::base::dbus::NameWatch m_watch;
    cutefish::base::dbus::Match m_propsMatch;
    cutefish::base::dbus::PendingCall m_reloadCall;
    bool m_daemonAvailable = false;
    std::string m_activeModel;
    std::string m_backend;
};

} // namespace settings

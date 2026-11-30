// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "base/signal.h"
#include "cutefish/networkmanager/network_model.h"

namespace settings::network {

// The networks the pages list: NetworkManager's, or the sample networks of
// --mock-network, which have no NetworkManager connection behind them.
class NetworkList
{
public:
    NetworkList();
    ~NetworkList();

    bool isMock() const { return !m_model; }
    const std::vector<nord::networkmanager::NetworkItem>& items() const;
    // One type of row, sorted for a list.
    std::vector<nord::networkmanager::NetworkItem> rows(nord::networkmanager::ConnectionType type) const;
    // The row whose key, connection path or SSID is the value.
    std::optional<nord::networkmanager::NetworkItem> find(const std::string& connectionPath,
                                                              const std::string& ssid = {}) const;

    nord::base::Signal<> changed;

private:
    std::unique_ptr<nord::networkmanager::NetworkModel> m_model;
    std::vector<nord::networkmanager::NetworkItem> m_mock;
    nord::base::Subscription m_subscription;
};

// The sample networks: a connected and a saved Wi-Fi network, two others,
// and two wired connections.
std::vector<nord::networkmanager::NetworkItem> mockNetworks();

} // namespace settings::network

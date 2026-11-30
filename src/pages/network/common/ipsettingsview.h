// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "base/signal.h"
#include "cutefish/networkmanager/ip_utils.h"
#include "ui/cell_layout.h"

namespace nord::networkmanager {
class Handler;
}

namespace nord::ui {
class ComboBox;
class DialogButton;
class Label;
class Switch;
class TextField;
}

namespace settings::network {

// How a saved network gets its addresses and name servers, shown in place of
// its details. Save writes the profile and applies it to the connection at
// once; onFinished follows a save or Cancel.
class IpSettingsView : public nord::ui::ColumnLayout
{
public:
    explicit IpSettingsView(std::string connectionPath);
    ~IpSettingsView() override;

    std::function<void()> onFinished;

protected:
    void layout() override;

private:
    struct FormRow
    {
        nord::ui::RowLayout* row;
        nord::ui::Label* label;
    };

    FormRow addRow(nord::ui::ColumnLayout* card, const std::string& label);
    nord::ui::TextField* addField(nord::ui::RowLayout* row, const std::string& placeholder);
    void load();
    nord::networkmanager::ip::Form collect() const;
    void fillFromCurrent(bool v4);
    void save();
    void update();

    std::string m_connectionPath;
    std::unique_ptr<nord::networkmanager::Handler> m_handler;
    std::vector<nord::base::Subscription> m_subscriptions;
    nord::networkmanager::ip::Form m_form;
    bool m_saving = false;
    std::string m_error;
    std::vector<nord::ui::Label*> m_fieldLabels;

    nord::ui::ComboBox* m_ipv4Method;
    nord::ui::RowLayout* m_ipv4AddressRow;
    nord::ui::TextField* m_ipv4Address;
    nord::ui::RowLayout* m_ipv4NetmaskRow;
    nord::ui::TextField* m_ipv4Netmask;
    nord::ui::RowLayout* m_ipv4GatewayRow;
    nord::ui::TextField* m_ipv4Gateway;
    nord::ui::ComboBox* m_ipv6Method;
    nord::ui::RowLayout* m_ipv6AddressRow;
    nord::ui::TextField* m_ipv6Address;
    nord::ui::RowLayout* m_ipv6PrefixRow;
    nord::ui::TextField* m_ipv6Prefix;
    nord::ui::RowLayout* m_ipv6GatewayRow;
    nord::ui::TextField* m_ipv6Gateway;
    nord::ui::RowLayout* m_automaticDnsRow;
    nord::ui::Switch* m_automaticDns;
    nord::ui::TextField* m_dns;
    nord::ui::Label* m_message;
    bool m_problem = false;
    nord::ui::DialogButton* m_saveButton;
};

} // namespace settings::network

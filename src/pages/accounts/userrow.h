// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include "ui/round_image_button.h"

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "base/signal.h"
#include "cutefish/accounts/user_account.h"
#include "widgets/listrow.h"

namespace nord::ui {
class Label;
}

namespace settings {

class UserAvatar;

// One account on the Users page: its picture, names and whether it is the
// one logged in, with an info button at the end for its details.
class UserRow : public ListRow
{
public:
    UserRow(std::shared_ptr<nord::accounts::UserAccount> account, int64_t loggedInUid);
    ~UserRow() override;

    const std::shared_ptr<nord::accounts::UserAccount>& account() const { return m_account; }
    // Shows a picture before the account has it.
    void showPicture(const std::string& path);

    std::function<void()> onPictureClicked;
    std::function<void()> onInfo;

protected:
    void layout() override;

private:
    void update();

    std::shared_ptr<nord::accounts::UserAccount> m_account;
    int64_t m_loggedInUid;
    nord::base::Subscription m_changed;
    UserAvatar* m_avatar;
    nord::ui::Label* m_userName;
    nord::ui::Label* m_realName;
    nord::ui::Label* m_loggedIn;
    nord::ui::RoundImageButton* m_info;
};

// The accounts in the service's order, the one logged in first.
std::vector<std::shared_ptr<nord::accounts::UserAccount>>
loggedInFirst(const std::vector<std::shared_ptr<nord::accounts::UserAccount>>& accounts, int64_t loggedInUid);

} // namespace settings

#include "../IconBadges.hpp"
#include "../classes/IBBadgePopup.hpp"
#include <Geode/binding/GJUserScore.hpp>
#include <Geode/modify/ProfilePage.hpp>
#include <Geode/ui/Button.hpp>
#include <jasmine/hook.hpp>

#include <alphalaneous.badgify/include/Badgify.hpp>

using namespace geode::prelude;

/*
class $modify(IBProfilePage, ProfilePage) {
    struct Fields {
        bool m_hasBadge;
    };

    static void onModify(ModifyBase<ModifyDerive<IBProfilePage, ProfilePage>>& self) {
        jasmine::hook::get(self.m_hooks, "ProfilePage::loadPageFromUserInfo", IconBadges::enabled);
    }

    void loadPageFromUserInfo(GJUserScore* score) {
        ProfilePage::loadPageFromUserInfo(score);

        auto f = m_fields.self();
        if (f->m_hasBadge) return;

        auto usernameMenu = m_mainLayer->getChildByID("username-menu");
        if (!usernameMenu) return;

        if (IconBadges::badges.contains(score->m_accountID)) {
            auto badgeSprite = CCSprite::createWithSpriteFrameName("gj_iconBtn_off_001.png");
            badgeSprite->setScale(0.65f);
            auto iconBadge = CCMenuItemSpriteExtra::create(badgeSprite, this, menu_selector(IBProfilePage::onIconBadge));
            iconBadge->setID("icon-badge"_spr);
            usernameMenu->addChild(iconBadge);
            usernameMenu->updateLayout();
            f->m_hasBadge = true;
        }
    }

    void onIconBadge(CCObject*) {
        IBBadgePopup::create(m_score)->show();
    }
};
*/

$on_mod(Loaded) {
    alpha::badgify::registerBadge(
        "icon-designer"_spr,
        "Icon Designer",
        "This user has designed several icons for <co>Geometry</c> <cj>Dash</c>. Click the badge above to learn more!",
        [] (const alpha::badgify::Badge& badgeFromAlpha) {
            if (!IconBadges::enabled) return;
            if (badgeFromAlpha.location != alpha::badgify::Location::Profile) return;
            GJUserScore* score = badgeFromAlpha.user.data();
            if (!IconBadges::badges.contains(score->m_accountID)) return;

            CCSprite* badgeSprite = CCSprite::createWithSpriteFrameName("gj_iconBtn_off_001.png");
            badgeSprite->setScale(0.65f);

            geode::Button* badgeButton = geode::Button::createWithNode(badgeSprite, [userScoreRef = badgeFromAlpha.user](auto sender) {
                IBBadgePopup::create(userScoreRef.data())->show();
            });

            alpha::badgify::setDescription("icon-designer"_spr,
                fmt::format(
                    "<cg>{}</c> has designed several icons for <co>Geometry Dash</c>. Click the badge above to learn more!",
                    static_cast<std::string>(score->m_userName)
                )
            );

            alpha::badgify::showBadge(badgeFromAlpha, geode::Ref(badgeButton));
        }
    );
}
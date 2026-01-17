// Copyright (c) 2025-2026 Tobias Erbsland - https://erbsland.dev
// SPDX-License-Identifier: Apache-2.0


#include "../StringHelper.hpp"

#include <erbsland/re/Error.hpp>
#include <erbsland/re/Features.hpp>
#include <erbsland/re/RegEx.hpp>
#include <erbsland/re/Settings.hpp>
#include <erbsland/unittest/UnitTest.hpp>

#include <format>
#include <string>


using namespace el::re;


TESTED_TARGETS(Settings) TAGS(Api Features)
class FeaturesAndSettingsTest final : public el::UnitTest {
public:
    void testFeatureToStringAndFormatter() {
        REQUIRE_EQUAL(std::string{toString(Feature::EscapeBell)}, std::string{"EscapeBell"});
        REQUIRE_EQUAL(std::format("{}", Feature::EscapeBell), std::string{"EscapeBell"});
    }

    void testFeaturesToStringAndFormatter() {
        REQUIRE_EQUAL(Features{}.toString(), std::string{});
        REQUIRE_EQUAL(std::format("{}", Features{}), std::string{});

        const auto features = Features{Feature::EscapeBell, Feature::PosixClasses, Feature::AnchorLowercaseZ};
        REQUIRE_EQUAL(features.toString(), std::string{"EscapeBell, PosixClasses, AnchorLowercaseZ"});
        REQUIRE_EQUAL(
            std::format("{}", features),
            std::string{"EscapeBell, PosixClasses, AnchorLowercaseZ"});
    }

    void testSettingsFeatureToggling() {
        Settings settings;
        REQUIRE(settings.hasFeature(Feature::EscapeBell));

        settings.disableFeature(Feature::EscapeBell);
        REQUIRE_FALSE(settings.hasFeature(Feature::EscapeBell));

        settings.enableFeature(Feature::EscapeBell);
        REQUIRE(settings.hasFeature(Feature::EscapeBell));
    }

    void testSettingsCaptureGroupCountIsIndependent() {
        Settings settings;

        settings.setMaximumGroupNestingDepth(3);
        settings.setMaximumCaptureGroupCount(7);

        REQUIRE_EQUAL(settings.maximumGroupNestingDepth(), 3U);
        REQUIRE_EQUAL(settings.maximumCaptureGroupCount(), 7U);
    }

    void testCompileRespectsMaximumPatternLength() {
        Settings settings;
        settings.setMaximumPatternLength(3);

        try {
            (void)RegEx::compile(EL_STR("abcd"), {}, settings);
            REQUIRE(false);
        } catch (const Error &e) {
            REQUIRE_EQUAL(e.category(), ErrorCategory::Parser);
            REQUIRE_EQUAL(e.message(), std::string{"The pattern exceeds the maximum length of 3 characters"});
        }
    }

    void testCompileRespectsMaximumCaptureGroupCount() {
        Settings settings;
        settings.setMaximumCaptureGroupCount(1);

        try {
            (void)RegEx::compile(EL_STR("(a)(b)"), {}, settings);
            REQUIRE(false);
        } catch (const Error &e) {
            REQUIRE_EQUAL(e.category(), ErrorCategory::Parser);
            REQUIRE_EQUAL(e.message(), std::string{"Maximum capture group count of 1 exceeded"});
        }
    }
};

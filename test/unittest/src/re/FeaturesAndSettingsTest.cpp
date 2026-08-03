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

TESTED_TARGETS(Settings)
TAGS(Api Features)
class FeaturesAndSettingsTest final : public el::UnitTest {
public:
    void testFeatureToStringAndFormatter() {
        const std::string featureText{toString(Feature::EscapeBell)};
        const auto formattedFeature = std::format("{}", Feature::EscapeBell);
        REQUIRE_EQUAL(featureText, "EscapeBell");
        REQUIRE_EQUAL(formattedFeature, "EscapeBell");
    }

    void testFeaturesToStringAndFormatter() {
        const Features emptyFeatures;
        const auto emptyText = emptyFeatures.toString();
        const auto formattedEmpty = std::format("{}", emptyFeatures);
        REQUIRE_EQUAL(emptyText, "");
        REQUIRE_EQUAL(formattedEmpty, "");

        const auto features = Features{Feature::EscapeBell, Feature::PosixClasses, Feature::AnchorLowercaseZ};
        const auto text = features.toString();
        const auto formatted = std::format("{}", features);
        REQUIRE_EQUAL(text, "EscapeBell, PosixClasses, AnchorLowercaseZ");
        REQUIRE_EQUAL(formatted, "EscapeBell, PosixClasses, AnchorLowercaseZ");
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
            REQUIRE_EQUAL(e.message(), "The pattern exceeds the maximum length of 3 characters");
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
            REQUIRE_EQUAL(e.message(), "Maximum capture group count of 1 exceeded");
        }
    }
};

#pragma once


#include <erbsland/re/Input.hpp>
#include <erbsland/re/Match.hpp>
#include <erbsland/re/RegEx.hpp>


class VectorMatch : public erbsland::re::Match32 {
public:
    using Match32::Match32;

public:
    VectorMatch(
        const el::re::ConstRegExPtr &regEx,
        const el::re::CaptureGroupList &captureGroupList,
        std::u32string &&capturedContent,
        const std::size_t offset)
    :
        Match32(regEx, captureGroupList),
        _capturedContent{std::move(capturedContent)},
        _offset{offset} {

    }
    ~VectorMatch() override = default;

protected:
    [[nodiscard]] auto getContentForGroup(
        const el::re::CaptureGroup &group) const noexcept -> std::u32string_view override {

        return std::u32string_view{_capturedContent}.substr(
            group.begin() - _offset, group.size());
    }

private:
    std::u32string _capturedContent;
    std::size_t _offset;
};


class VectorInput : public erbsland::re::Input32 {
public:
    explicit VectorInput(const std::vector<char32_t> &textVector) : _vectorRef(textVector) {};
    ~VectorInput() override = default;

public:
    [[nodiscard]] auto read() -> el::re::CharAndPosition override {
        if (_position >= _vectorRef.size()) {
            return {0, _position};
        }
        const auto position = _position;
        const auto character = _vectorRef.at(position);
        _position += 1;
        return {character, position};
    }
    [[nodiscard]] auto peek() -> el::re::CharAndPosition override {
        const auto character = _vectorRef.at(_position);
        return {character, _position};
    }
    void skip(const std::size_t characterCount) override {
        _position += characterCount;
        if (_position > _vectorRef.size()) {
            _position = _vectorRef.size();
        }
    }
    [[nodiscard]] auto createMatch(
        el::re::ConstRegExPtr regEx,
        el::re::CaptureGroupList captureGroupList) -> el::re::Match32Ptr override {

        std::u32string capturedContent;
        const std::size_t offset = captureGroupList.front().begin();
        for (std::size_t i = 0; i < captureGroupList.size(); ++i) {
            capturedContent.push_back(_vectorRef.at(i + offset));
        }
        return std::make_shared<VectorMatch>(
            std::move(regEx),
            std::move(captureGroupList),
            std::move(capturedContent), offset);
    }

private:
    const std::vector<char32_t> &_vectorRef;
    std::size_t _position = 0;
};


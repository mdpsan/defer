#pragma once

#include <functional>
#include <utility>

namespace defer {

template<typename F>
class scope_guard {
public:
    explicit scope_guard(F&& fn) : fn_(std::forward<F>(fn)), active_(true) {}

    scope_guard(scope_guard&& other) noexcept
        : fn_(std::move(other.fn_)), active_(other.active_) {
        other.dismiss();
    }

    ~scope_guard() {
        if (active_) {
            fn_();
        }
    }

    void dismiss() noexcept { active_ = false; }

    scope_guard(const scope_guard&) = delete;
    scope_guard& operator=(const scope_guard&) = delete;
    scope_guard& operator=(scope_guard&&) = delete;

private:
    F fn_;
    bool active_;
};

template<typename F>
scope_guard<F> make_guard(F&& fn) {
    return scope_guard<F>(std::forward<F>(fn));
}

namespace detail {
    struct defer_helper {
        template<typename F>
        scope_guard<F> operator<<(F&& fn) const {
            return scope_guard<F>(std::forward<F>(fn));
        }
    };
}

#define DEFER_CONCAT_(a, b) a##b
#define DEFER_CONCAT(a, b) DEFER_CONCAT_(a, b)
#define defer auto DEFER_CONCAT(_defer_, __LINE__) = ::defer::detail::defer_helper() << [&]()

} // namespace defer

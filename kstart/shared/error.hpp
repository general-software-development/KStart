#include <memory>
#include <string>
#include "types.hpp"

namespace kstart {
    enum class Errno : u64 {
        ToDriverCommunicationFailed = 1
    };

    template <typename T = void>
    struct Error {
        Errno no;
        std::string msg;
        std::shared_ptr<T> data;
    };

    template <>
    struct Error<void> {
        Errno no;
        std::string msg;
    };

    template <typename T, typename ET = void>
    class ErrorOr {
        public:
        ErrorOr(T value) {
            m_is_error = false;
            m_data = value;
        };
        ErrorOr<T, ET> static failed(Error<T, ET> err) {
            return ErrorOr<T, ET>(err);
        }

        flag_t is_error() {
            return m_is_error;
        }

        T& get_data() {
            return m_data;
        }

        Error<ET> get_error() {
            return error;
        }

        private:
        ErrorOr(Error<ET> err)
        : m_error(std::forward(err))
        , m_is_error(true) {}

        T m_data {};
        Error<ET> error;
        flag_t m_is_error = false;
    };

    template <typename T, typename ET = void>
    T MUST(ErrorOr<T, ET> result) {
        if (result.is_error()) {
            throw result.get_error();
        }
        return result.get_data();
    }
}

#define TRY(expr)                       \
    ({                                  \
        auto _result = (expr);          \
        if (_result.is_error())         \
            return _result.get_error(); \
        std::move(_result.get_data());  \
    })

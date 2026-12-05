#include <string>
#include <fcntl.h>
#include <unistd.h>
#include "types.hpp"
#include "error.hpp"

namespace kstart::driver {
    ErrorOr<void> panic(std::string reason) {
        fd_t fd = open("/proc/kstart/panic", O_WRONLY);

        if (fd >= 0) {
            write(fd, "\1", 5);
            close(fd);
        } else {
            return ErrorOr<void>::failed(Error<void> {
                .no = kstart::Errno::ToDriverCommunicationFailed ,
                .msg = "Failed to trigger a kernel panic"
            });
        }
    }
}

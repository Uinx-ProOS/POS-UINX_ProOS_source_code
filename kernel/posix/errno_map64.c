#include "posix/errno_map64.h"

const char *posix_strerror(int err) {
    if (err < 0) err = -err;
    switch (err) {
        case P_OK:     return "Success";
        case P_EPERM:  return "Operation not permitted";
        case P_ENOENT: return "No such file or directory";
        case P_EIO:    return "Input/output error";
        case P_EBADF:  return "Bad file descriptor";
        case P_ENOMEM: return "Cannot allocate memory";
        case P_EACCES: return "Permission denied";
        case P_EEXIST: return "File exists";
        case P_EINVAL: return "Invalid argument";
        case P_ENOSPC: return "No space left on device";
        default:       return "Unknown error";
    }
}

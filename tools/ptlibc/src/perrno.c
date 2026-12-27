#include "../include/perrno.h"

const char *p_strerror(int errnum) {
    switch (errnum) {
        case 0:          return "Success";
        case P_EPERM:    return "Operation not permitted";
        case P_ENOENT:   return "No such file or directory";
        case P_ESRCH:    return "No such process";
        case P_EINTR:    return "Interrupted system call";
        case P_EIO:      return "Input/output error";
        case P_EBADF:    return "Bad file descriptor";
        case P_ECHILD:   return "No child processes";
        case P_EAGAIN:   return "Resource temporarily unavailable";
        case P_ENOMEM:   return "Cannot allocate memory";
        case P_EACCES:   return "Permission denied";
        case P_EEXIST:   return "File exists";
        case P_ENOTDIR:  return "Not a directory";
        case P_EISDIR:   return "Is a directory";
        case P_EINVAL:   return "Invalid argument";
        case P_EMFILE:   return "Too many open files";
        case P_EPIPE:    return "Broken pipe";
        default:         return "Unknown error";
    }
}

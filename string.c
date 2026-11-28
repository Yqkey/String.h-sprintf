#include "s21_string.h"

#include <limits.h>
#include <errno.h>

#ifdef __APPLE__
 #define ERRORS_MESSAGES { \
    [EPERM] = "Operation not permitted", \
    [ENOENT] = "No such file or directory", \
    [ESRCH] = "No such process", \
    [EINTR] = "Interrupted system call", \
    [EIO] = "Input/output error", \
    [ENXIO] = "Device not configured", \
    [E2BIG] = "Argument list too long", \
    [ENOEXEC] = "Exec format error", \
    [EBADF] = "Bad file descriptor", \
    [ECHILD] = "No child processes", \
    [EDEADLK] = "Resource deadlock avoided", \
    [ENOMEM] = "Cannot allocate memory", \
    [EACCES] = "Permission denied", \
    [EFAULT] = "Bad address", \
    [ENOTBLK] = "Block device required", \
    [EBUSY] = "Resource busy", \
    [EEXIST] = "File exists", \
    [EXDEV] = "Cross-device link", \
    [ENODEV] = "Operation not supported by device", \
    [ENOTDIR] = "Not a directory", \
    [EISDIR] = "Is a directory", \
    [EINVAL] = "Invalid argument", \
    [ENFILE] = "Too many open files in system", \
    [EMFILE] = "Too many open files", \
    [ENOTTY] = "Inappropriate ioctl for device", \
    [ETXTBSY] = "Text file busy", \
    [EFBIG] = "File too large", \
    [ENOSPC] = "No space left on device", \
    [ESPIPE] = "Illegal seek", \
    [EROFS] = "Read-only file system", \
    [EMLINK] = "Too many links", \
    [EPIPE] = "Broken pipe", \
    [EDOM] = "Numerical argument out of domain", \
    [ERANGE] = "Result too large", \
    [EAGAIN] = "Resource temporarily unavailable", \
    [EINPROGRESS] = "Operation now in progress", \
    [EALREADY] = "Operation already in progress", \
    [ENOTSOCK] = "Socket operation on non-socket", \
    [EDESTADDRREQ] = "Destination address required", \
    [EMSGSIZE] = "Message too long", \
    [EPROTOTYPE] = "Protocol wrong type for socket", \
    [ENOPROTOOPT] = "Protocol not available", \
    [EPROTONOSUPPORT] = "Protocol not supported", \
    [ESOCKTNOSUPPORT] = "Socket type not supported", \
    [ENOTSUP] = "Operation not supported", \
    [EPFNOSUPPORT] = "Protocol family not supported", \
    [EAFNOSUPPORT] = "Address family not supported by protocol family", \
    [EADDRINUSE] = "Address already in use", \
    [EADDRNOTAVAIL] = "Can't assign requested address", \
    [ENETDOWN] = "Network is down", \
    [ENETUNREACH] = "Network is unreachable", \
    [ENETRESET] = "Network dropped connection on reset", \
    [ECONNABORTED] = "Software caused connection abort", \
    [ECONNRESET] = "Connection reset by peer", \
    [ENOBUFS] = "No buffer space available", \
    [EISCONN] = "Socket is already connected", \
    [ENOTCONN] = "Socket is not connected", \
    [ESHUTDOWN] = "Can't send after socket shutdown", \
    [ETOOMANYREFS] = "Too many references: can't splice", \
    [ETIMEDOUT] = "Operation timed out", \
    [ECONNREFUSED] = "Connection refused", \
    [ELOOP] = "Too many levels of symbolic links", \
    [ENAMETOOLONG] = "File name too long", \
    [EHOSTDOWN] = "Host is down", \
    [EHOSTUNREACH] = "No route to host", \
    [ENOTEMPTY] = "Directory not empty", \
    [EPROCLIM] = "Too many processes", \
    [EUSERS] = "Too many users", \
    [EDQUOT] = "Disc quota exceeded", \
    [ESTALE] = "Stale NFS file handle", \
    [EREMOTE] = "Too many levels of remote in path", \
    [EBADRPC] = "RPC struct is bad", \
    [ERPCMISMATCH] = "RPC version wrong", \
    [EPROGUNAVAIL] = "RPC prog. not avail", \
    [EPROGMISMATCH] = "Program version wrong", \
    [EPROCUNAVAIL] = "Bad procedure for program", \
    [ENOLCK] = "No locks available", \
    [ENOSYS] = "Function not implemented", \
    [EFTYPE] = "Inappropriate file type or format", \
    [EAUTH] = "Authentication error", \
    [ENEEDAUTH] = "Need authenticator", \
    [EPWROFF] = "Device power is off", \
    [EDEVERR] = "Device error", \
    [EOVERFLOW] = "Value too large to be stored in data type", \
    [EBADEXEC] = "Bad executable (or shared library)", \
    [EBADARCH] = "Bad CPU type in executable", \
    [ESHLIBVERS] = "Shared library version mismatch", \
    [EBADMACHO] = "Malformed Mach-o file", \
    [ECANCELED] = "Operation canceled", \
    [EIDRM] = "Identifier removed", \
    [ENOMSG] = "No message of desired type", \
    [EILSEQ] = "Illegal byte sequence", \
    [ENOATTR] = "Attribute not found", \
    [EBADMSG] = "Bad message", \
    [EMULTIHOP] = "EMULTIHOP (Reserved)", \
    [ENODATA] = "No message available on STREAM", \
    [ENOLINK] = "ENOLINK (Reserved)", \
    [ENOSR] = "No STREAM resources", \
    [ENOSTR] = "Not a STREAM", \
    [EPROTO] = "Protocol error", \
    [ETIME] = "STREAM ioctl timeout", \
    [EOPNOTSUPP] = "Operation not supported on socket", \
    [ENOPOLICY] = "Policy not found", \
    [ENOTRECOVERABLE] = "State not recoverable", \
    [EOWNERDEAD] = "Previous owner died", \
    [EQFULL] = "Interface output queue is full", \
    [107] = "Capabilities insufficient" \
}

#elif defined(__linux__)
 #define ERRORS_MESSAGES { \
    [0] = "Success", \
    [EPERM] = "Operation not permitted", \
    [ENOENT] = "No such file or directory", \
    [ESRCH] = "No such process", \
    [EINTR] = "Interrupted system call", \
    [EIO] = "Input/output error", \
    [ENXIO] = "No such device or address", \
    [E2BIG] = "Argument list too long", \
    [ENOEXEC] = "Exec format error", \
    [EBADF] = "Bad file descriptor", \
    [ECHILD] = "No child processes", \
    [EAGAIN] = "Resource temporarily unavailable", \
    [ENOMEM] = "Cannot allocate memory", \
    [EACCES] = "Permission denied", \
    [EFAULT] = "Bad address", \
    [ENOTBLK] = "Block device required", \
    [EBUSY] = "Device or resource busy", \
    [EEXIST] = "File exists", \
    [EXDEV] = "Invalid cross-device link", \
    [ENODEV] = "No such device", \
    [ENOTDIR] = "Not a directory", \
    [EISDIR] = "Is a directory", \
    [EINVAL] = "Invalid argument", \
    [ENFILE] = "Too many open files in system", \
    [EMFILE] = "Too many open files", \
    [ENOTTY] = "Inappropriate ioctl for device", \
    [ETXTBSY] = "Text file busy", \
    [EFBIG] = "File too large", \
    [ENOSPC] = "No space left on device", \
    [ESPIPE] = "Illegal seek", \
    [EROFS] = "Read-only file system", \
    [EMLINK] = "Too many links", \
    [EPIPE] = "Broken pipe", \
    [EDOM] = "Numerical argument out of domain", \
    [ERANGE] = "Numerical result out of range", \
    [EDEADLK] = "Resource deadlock avoided", \
    [ENAMETOOLONG] = "File name too long", \
    [ENOLCK] = "No locks available", \
    [ENOSYS] = "Function not implemented", \
    [ENOTEMPTY] = "Directory not empty", \
    [ELOOP] = "Too many levels of symbolic links", \
    [ENOMSG] = "No message of desired type", \
    [EIDRM] = "Identifier removed", \
    [ECHRNG] = "Channel number out of range", \
    [EL2NSYNC] = "Level 2 not synchronized", \
    [EL3HLT] = "Level 3 halted", \
    [EL3RST] = "Level 3 reset", \
    [ELNRNG] = "Link number out of range", \
    [EUNATCH] = "Protocol driver not attached", \
    [ENOCSI] = "No CSI structure available", \
    [EL2HLT] = "Level 2 halted", \
    [EBADE] = "Invalid exchange", \
    [EBADR] = "Invalid request descriptor", \
    [EXFULL] = "Exchange full", \
    [ENOANO] = "No anode", \
    [EBADRQC] = "Invalid request code", \
    [EBADSLT] = "Invalid slot", \
    [EBFONT] = "Bad font file format", \
    [ENOSTR] = "Device not a stream", \
    [ENODATA] = "No data available", \
    [ETIME] = "Timer expired", \
    [ENOSR] = "Out of streams resources", \
    [ENONET] = "Machine is not on the network", \
    [ENOPKG] = "Package not installed", \
    [EREMOTE] = "Object is remote", \
    [ENOLINK] = "Link has been severed", \
    [EADV] = "Advertise error", \
    [ESRMNT] = "Srmount error", \
    [ECOMM] = "Communication error on send", \
    [EPROTO] = "Protocol error", \
    [EMULTIHOP] = "Multihop attempted", \
    [EDOTDOT] = "RFS specific error", \
    [EBADMSG] = "Bad message", \
    [EOVERFLOW] = "Value too large for defined data type", \
    [ENOTUNIQ] = "Name not unique on network", \
    [EBADFD] = "File descriptor in bad state", \
    [EREMCHG] = "Remote address changed", \
    [ELIBACC] = "Can not access a needed shared library", \
    [ELIBBAD] = "Accessing a corrupted shared library", \
    [ELIBSCN] = ".lib section in a.out corrupted", \
    [ELIBMAX] = "Attempting to link in too many shared libraries", \
    [ELIBEXEC] = "Cannot exec a shared library directly", \
    [EILSEQ] = "Invalid or incomplete multibyte or wide character", \
    [ERESTART] = "Interrupted system call should be restarted", \
    [ESTRPIPE] = "Streams pipe error", \
    [EUSERS] = "Too many users", \
    [ENOTSOCK] = "Socket operation on non-socket", \
    [EDESTADDRREQ] = "Destination address required", \
    [EMSGSIZE] = "Message too long", \
    [EPROTOTYPE] = "Protocol wrong type for socket", \
    [ENOPROTOOPT] = "Protocol not available", \
    [EPROTONOSUPPORT] = "Protocol not supported", \
    [ESOCKTNOSUPPORT] = "Socket type not supported", \
    [EOPNOTSUPP] = "Operation not supported", \
    [EPFNOSUPPORT] = "Protocol family not supported", \
    [EAFNOSUPPORT] = "Address family not supported by protocol", \
    [EADDRINUSE] = "Address already in use", \
    [EADDRNOTAVAIL] = "Cannot assign requested address", \
    [ENETDOWN] = "Network is down", \
    [ENETUNREACH] = "Network is unreachable", \
    [ENETRESET] = "Network dropped connection on reset", \
    [ECONNABORTED] = "Software caused connection abort", \
    [ECONNRESET] = "Connection reset by peer", \
    [ENOBUFS] = "No buffer space available", \
    [EISCONN] = "Transport endpoint is already connected", \
    [ENOTCONN] = "Transport endpoint is not connected", \
    [ESHUTDOWN] = "Cannot send after transport endpoint shutdown", \
    [ETOOMANYREFS] = "Too many references: cannot splice", \
    [ETIMEDOUT] = "Connection timed out", \
    [ECONNREFUSED] = "Connection refused", \
    [EHOSTDOWN] = "Host is down", \
    [EHOSTUNREACH] = "No route to host", \
    [EALREADY] = "Operation already in progress", \
    [EINPROGRESS] = "Operation now in progress", \
    [ESTALE] = "Stale file handle", \
    [EUCLEAN] = "Structure needs cleaning", \
    [ENOTNAM] = "Not a XENIX named type file", \
    [ENAVAIL] = "No XENIX semaphores available", \
    [EISNAM] = "Is a named type file", \
    [EREMOTEIO] = "Remote I/O error", \
    [EDQUOT] = "Disk quota exceeded", \
    [ENOMEDIUM] = "No medium found", \
    [EMEDIUMTYPE] = "Wrong medium type", \
    [ECANCELED] = "Operation canceled", \
    [ENOKEY] = "Required key not available", \
    [EKEYEXPIRED] = "Key has expired", \
    [EKEYREVOKED] = "Key has been revoked", \
    [EKEYREJECTED] = "Key was rejected by service", \
    [EOWNERDEAD] = "Owner died", \
    [ENOTRECOVERABLE] = "State not recoverable", \
    [ERFKILL] = "Operation not possible due to RF-kill", \
    [EHWPOISON] = "Memory page has hardware error" \
}
#endif

void *s21_memchr(const void *str, int c, size_t n) {
    size_t i;
    void *p = NULL;
    unsigned char ch = (unsigned char)c;
    const unsigned char *ptr = str;

    for (i = 0; i < n && p == NULL; i++) { 
        if (ptr[i] == ch) {
            p = (void *)&ptr[i];
        }
    }

    return p;
}

int s21_memcmp(const void *str1, const void *str2, size_t n) {
    const unsigned char *p1 = str1;
    const unsigned char *p2 = str2;
    size_t i;
    int result = 0;

    for(i = 0; i < n && result == 0; i++) {
        result = p1[i] - p2[i];
    }

    return result; 
}

void *s21_memcpy(void *dest, const void *src, size_t n) {
    size_t i;
    const unsigned char *p1 = src;
    unsigned char *p2 = dest;


    for(i = 0; i < n; i++) {
        p2[i] = p1[i]; 
    }

    return dest;

}

void *s21_memset(void *str, int c, size_t n) {
    size_t i;
    unsigned char *p1 = str;
    unsigned char ch = (unsigned char)c;

    for(i = 0; i < n; i++) {
        p1[i] = ch;

    }

    return str;
}

char *s21_strncat(char *dest, const char *src, size_t n) {
    size_t i = 0, j = 0;

    while (dest[i] != '\0') {
        i++;
    }

    for (j = 0; j < n && src[j] != '\0'; j++)
    {
        dest[i] = src[j];
        i++;
    }

    dest[i] = '\0';

    return dest;
}

char *s21_strchr(const char *str, int c) {
    size_t i;
    unsigned char ch = (unsigned char) c;
    char *p = NULL;
    int a = 1;

    for(i = 0; a == 1; i++) {
        if ((unsigned char) str[i] == ch) {
            p = (char *) &str[i];
            a = 0;
        }
        if ((unsigned char) str[i] == '\0') {
            a = 0;
        }
    }
    return p;
}

int s21_strncmp(const char *str1, const char *str2, size_t n) {
    size_t i;
    int result = 0, a = 1;

    for(i = 0; i < n && result == 0 && a == 1; i++) {
        result = (unsigned char)str1[i] - (unsigned char)str2[i];

        if (str1[i] == '\0' || str2[i] == '\0') {
            a = 0;
        }
    }

    return result; 
}

char *s21_strncpy(char *dest, const char *src, size_t n) {
    size_t i;

    for(i = 0; i < n; i++) {

        if (src[i] != '\0') {
            dest[i] = src[i]; 
        }
        else {
            dest[i] = '\0';
        }
    }

    return dest;

}

size_t s21_strcspn(const char *str1, const char *str2) {
    size_t i, j, count = 0;
    int found = 0;
    
    for (i = 0; found == 0 && str1[i] != '\0'; i++)
    {
        for (j = 0; found == 0 && str2[j] != '\0';j++)
        {
            if(str1[i] == str2[j])
            {
                found = 1;
            }
        }

        if (found == 0)
        {
            count++;
        }
    }

    return count;
}

char *s21_strerror(int errnum) {
    static const char *errors[] = ERRORS_MESSAGES;
    static char buffer[50];
    #ifdef __APPLE__
        const char *prefix = "Unknown error: ";
    #elif defined(__linux__)
        const char *prefix = "Unknown error ";
    #endif

    
    char digits[sizeof(unsigned int) * CHAR_BIT + 1];
    char *numerr = NULL;
    size_t i = 0;
    int j = 0;

    if (errnum == 0) {
    #ifdef __APPLE__
        numerr = "Undefined error: 0";
    #elif defined(__linux__)
        numerr = "Success";
    #endif
    }
    else if (errnum >= 0 && 
        (size_t) errnum < sizeof(errors) / sizeof(errors[0]) && 
        errors[errnum] != NULL) {
        numerr = (char *)errors[errnum];
    }
    else{
        unsigned int value = (unsigned int) errnum;

        while (prefix[i] != '\0') {
            buffer[i] = prefix[i];
            i++;
        }

        if (errnum < 0) {
            value = 0u - value;
            buffer[i] = '-';
            i++;
        }

        if (value == 0) {
            digits[j] = '0';
            j++;
        }

        while (value != 0) {
            digits[j] = (value % 10) + '0';
            value /= 10;
            j++;
        }

        digits[j] = '\0';

        while (j != 0) {
            buffer[i] = digits[j-1];
            i++;
            j--;
        }

        buffer[i] = '\0';

        numerr = &buffer[0];
    }

    return numerr;
} 

size_t s21_strlen(const char *str) {
    size_t i;

    for (i = 0; str[i] != '\0'; i++) {
    }

    return i;
}

char *s21_strpbrk(const char *str1, const char *str2) {  
    size_t i, j;
    int found = 0;
    char *result = NULL;
    
    for (i = 0; found == 0 && str1[i] != '\0'; i++)
    {
        for (j = 0; found == 0 && str2[j] != '\0';j++)
        {
            if(str1[i] == str2[j])
            {
                result = (char*) &str1[i];
                found = 1;
            }
        }
    }

    return result;
}


char *s21_strrchr(const char *str, int c) {
    size_t i;
    unsigned char ch = (unsigned char) c;
    char *p = NULL;
    int a = 1;

    for(i = 0; a == 1; i++) {
        if ((unsigned char) str[i] == ch) {
            p = (char *) &str[i];
        }
        if ((unsigned char) str[i] == '\0') {
            a = 0;
        }
    }
    return p;


}

char *s21_strstr(const char *haystack, const char *needle) {
    size_t i, j;
    char *p = NULL;
    int a = 1;

    if (needle[0] == '\0')
        {
            p = (char *) &haystack[0];
        }

    for (i = 0; haystack[i] != '\0' && p == NULL; i++) {

        a = 1;

        for (j = 0; a == 1;) { 

            if (haystack[i + j] == needle[j]) {
                j++;
            }
            else
            {
                a = 0;
            }

             if (needle[j] == '\0') {
                p = (char *) &haystack[i];
                a = 0;
            }

            if (haystack[i + j] == '\0') {
                a = 0;
            }
        }
    }   

    return p;
}

char *s21_strtok(char *str, const char *delim) {
    size_t i, j;
    int continue_search = 1, is_delimiter = 0;
    char *p = NULL;
    static char *next = NULL;

    if (delim == NULL) {
        next = NULL;
        continue_search = 0;
    }

    if (str == NULL) {
        str = next;
    }

    if (str == NULL) {
        continue_search = 0;
    }

    for(j = 0; continue_search == 1 && str[j] != '\0'; j++) {

        is_delimiter = 0;

        for(i = 0; delim[i] != '\0' && is_delimiter == 0; i++)
        {
            if (str[j] == delim[i])
            {
                is_delimiter = 1;
            }
        }

        if (is_delimiter == 0 && p == NULL)
        {
            p = &str[j];
        }

        if (is_delimiter == 1  && p != NULL) {
            str[j] = '\0';
            next = &str[j + 1];
            continue_search = 0;
            
        }
    }

    if (continue_search == 1) {
        next = NULL;
    }

    return p;
}

/* SQLite as WFS-DIY builds it: sqlite3.c is the untouched amalgamation, and the
   options are here. The app only reads databases it has loaded into memory
   (d&b ArrayCalc projects, Source/Helpers/SystemImport), so everything that
   loads code or touches the disk by itself is left out.

   Only this file is compiled. */

#if defined (__GNUC__) || defined (__clang__)
 /* The desktop's own libraries may bring another SQLite into the process */
 #define SQLITE_API __attribute__ ((visibility ("hidden")))
#endif

#define SQLITE_OMIT_LOAD_EXTENSION 1
#define SQLITE_DQS 0
#define SQLITE_TRUSTED_SCHEMA 0
#define SQLITE_TEMP_STORE 3
#define SQLITE_DEFAULT_MEMSTATUS 0
#define SQLITE_OMIT_DEPRECATED 1

#if defined (_MSC_VER)
 #pragma warning (push, 0)
#elif defined (__clang__)
 #pragma clang diagnostic push
 #pragma clang diagnostic ignored "-Weverything"
#elif defined (__GNUC__)
 #pragma GCC diagnostic push
 #pragma GCC diagnostic ignored "-Wall"
 #pragma GCC diagnostic ignored "-Wextra"
#endif

#include "sqlite3.c"

#if defined (_MSC_VER)
 #pragma warning (pop)
#elif defined (__clang__)
 #pragma clang diagnostic pop
#elif defined (__GNUC__)
 #pragma GCC diagnostic pop
#endif

#include <sqlite3.hpp>

sqlite3_db_ptr open_from_header() {
    return sqlite3_open(":memory:");
}

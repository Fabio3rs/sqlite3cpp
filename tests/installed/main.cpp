import sqlite3;

sqlite3_db_ptr open_from_header();

int main() {
    auto db = open_from_header();
    auto stmt = sqlite3_prepare_v2(db, "SELECT 42");
    return sqlite3_step(stmt) == SQLITE_ROW && sqlite3_column_int(stmt, 0) == 42 ? 0 : 1;
}

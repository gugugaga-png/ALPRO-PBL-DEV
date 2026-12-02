
#include "fitur/json_storage.h"
#include "fitur/seeder.h"
#include "fitur/auth.h"
#include "fitur/menu.h"

int main() {
    loadAllDataJSON();
    if (list_users.empty()) runSeederAkun();
    if (list_prodi.empty()) runSeederProdi();
    saveAllDataJSON();

    while (true) {
        User* current = login();
        if (current == nullptr) break;

        if (current->role == "admin")                  menuAdmin(*current);
        else if (current->role == "penulis_penerbit")  menuPenulis(*current);
        else if (current->role == "user") {
            tampilkanSmartRecommendation(*current);
            menuUser(*current);
        }
        saveAllDataJSON();
    }
    cout << "Terima kasih. Program selesai.\n";
    return 0;
}

#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/driver.h>
#include <cppconn/connection.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>
#include <iostream>
#include <string>

using namespace std;

void afficherEtudiants(sql::Connection* con) {
    sql::Statement* stmt = con->createStatement();
    sql::ResultSet* res = stmt->executeQuery("SELECT id, nom, moyenne FROM etudiant ORDER BY nom");

    cout << "\nID  | Nom                  | Moyenne\n";
    cout << "----+----------------------+--------\n";
    while (res->next()) {
        cout << res->getInt(1) << "   | "
            << res->getString(2) << " | "
            << res->getDouble(3) << "\n";
    }
    delete res;
    delete stmt;
}

void afficherMatieres(sql::Connection* con) {
    sql::Statement* stmt = con->createStatement();
    sql::ResultSet* res = stmt->executeQuery("SELECT id, design, coef FROM matiere ORDER BY design");

    cout << "\nID  | Matiere              | Coef\n";
    cout << "----+----------------------+-----\n";
    while (res->next()) {
        cout << res->getInt(1) << "   | "
            << res->getString(2) << " | "
            << res->getInt(3) << "\n";
    }
    delete res;
    delete stmt;
}

void afficherNotes(sql::Connection* con) {
    sql::Statement* stmt = con->createStatement();
    sql::ResultSet* res = stmt->executeQuery(
        "SELECT e.id, e.nom, m.design, n.note "
        "FROM note n "
        "JOIN etudiant e ON e.id = n.id_etudiant "
        "JOIN matiere m ON m.id = n.id_matiere "
        "ORDER BY e.nom, m.design"
    );

    cout << "\nID Etu | Etudiant     | Matiere      | Note\n";
    cout << "-------+--------------+--------------+-----\n";
    while (res->next()) {
        cout << res->getInt(1) << "      | "
            << res->getString(2) << " | "
            << res->getString(3) << " | "
            << res->getDouble(4) << "\n";
    }
    delete res;
    delete stmt;
}

void afficherAudit(sql::Connection* con) {
    sql::Statement* stmt = con->createStatement();
    sql::ResultSet* res = stmt->executeQuery(
        "SELECT type_operation, date_operation, id_etudiant, nom, design, "
        "note_ancien, note_nouveau, utilisateur "
        "FROM audit_note ORDER BY date_operation DESC"
    );

    cout << "\nType   | Date                | ID | Nom        | Matiere  | Ancien | Nouveau | Utilisateur\n";
    cout << "-------+---------------------+----+------------+----------+--------+---------+------------\n";

    while (res->next()) {
        cout << res->getString(1) << " | "
            << res->getString(2) << " | "
            << res->getInt(3) << "  | "
            << res->getString(4) << " | "
            << res->getString(5) << " | "
            << res->getString(6) << "   | "
            << res->getString(7) << "   | "
            << res->getString(8) << "\n";
    }
    delete res;

    res = stmt->executeQuery(
        "SELECT "
        "COUNT(CASE WHEN type_operation='INSERT' THEN 1 END) AS nb_insert, "
        "COUNT(CASE WHEN type_operation='UPDATE' THEN 1 END) AS nb_update, "
        "COUNT(CASE WHEN type_operation='DELETE' THEN 1 END) AS nb_delete "
        "FROM audit_note"
    );
    if (res->next()) {
        cout << "\n==========================================\n";
        cout << "  Insertions    : " << res->getInt(1) << "\n";
        cout << "  Modifications : " << res->getInt(2) << "\n";
        cout << "  Suppressions  : " << res->getInt(3) << "\n";
        cout << "==========================================\n";
    }
    delete res;
    delete stmt;
}

void ajouterEtudiant(sql::Connection* con) {
    string nom;
    cout << "Nom de l'etudiant: ";
    cin.ignore();
    getline(cin, nom);

    sql::PreparedStatement* prep = con->prepareStatement(
        "INSERT INTO etudiant(nom, moyenne) VALUES (?, 0)"
    );
    prep->setString(1, nom);
    prep->execute();
    delete prep;
    cout << "Etudiant ajoute.\n";
}

void modifierEtudiant(sql::Connection* con) {
    afficherEtudiants(con);
    int id;
    string nom;
    cout << "\nID etudiant a modifier: "; cin >> id;
    cout << "Nouveau nom: ";
    cin.ignore();
    getline(cin, nom);

    sql::PreparedStatement* prep = con->prepareStatement(
        "UPDATE etudiant SET nom=? WHERE id=?"
    );
    prep->setString(1, nom);
    prep->setInt(2, id);
    prep->execute();
    delete prep;
    cout << "Etudiant modifie.\n";
}

void supprimerEtudiant(sql::Connection* con) {
    afficherEtudiants(con);
    int id;
    cout << "\nID etudiant a supprimer: "; cin >> id;

    sql::PreparedStatement* prep = con->prepareStatement(
        "DELETE FROM etudiant WHERE id=?"
    );
    prep->setInt(1, id);
    prep->execute();
    delete prep;
    cout << "Etudiant supprime.\n";
}

void menuEtudiants(sql::Connection* con) {
    int choix = 0;
    do {
        cout << "\n--- GESTION ETUDIANTS ---\n";
        cout << "1. Afficher etudiants\n";
        cout << "2. Ajouter etudiant\n";
        cout << "3. Modifier etudiant\n";
        cout << "4. Supprimer etudiant\n";
        cout << "0. Retour\n";
        cout << "Choix: "; cin >> choix;
        switch (choix) {
        case 1: afficherEtudiants(con); break;
        case 2: ajouterEtudiant(con);   break;
        case 3: modifierEtudiant(con);  break;
        case 4: supprimerEtudiant(con); break;
        }
    } while (choix != 0);
}

void ajouterMatiere(sql::Connection* con) {
    string design;
    int coef;
    cout << "Nom de la matiere: ";
    cin.ignore();
    getline(cin, design);
    cout << "Coefficient: "; cin >> coef;

    sql::PreparedStatement* prep = con->prepareStatement(
        "INSERT INTO matiere(design, coef) VALUES (?, ?)"
    );
    prep->setString(1, design);
    prep->setInt(2, coef);
    prep->execute();
    delete prep;
    cout << "Matiere ajoutee.\n";
}

void modifierMatiere(sql::Connection* con) {
    afficherMatieres(con);
    int id, coef;
    string design;
    cout << "\nID matiere a modifier: "; cin >> id;
    cout << "Nouveau nom: ";
    cin.ignore();
    getline(cin, design);
    cout << "Nouveau coefficient: "; cin >> coef;

    sql::PreparedStatement* prep = con->prepareStatement(
        "UPDATE matiere SET design=?, coef=? WHERE id=?"
    );
    prep->setString(1, design);
    prep->setInt(2, coef);
    prep->setInt(3, id);
    prep->execute();
    delete prep;
    cout << "Matiere modifiee.\n";
}

void supprimerMatiere(sql::Connection* con) {
    afficherMatieres(con);
    int id;
    cout << "\nID matiere a supprimer: "; cin >> id;

    sql::PreparedStatement* prep = con->prepareStatement(
        "DELETE FROM matiere WHERE id=?"
    );
    prep->setInt(1, id);
    prep->execute();
    delete prep;
    cout << "Matiere supprimee.\n";
}

void menuMatieres(sql::Connection* con) {
    int choix = 0;
    do {
        cout << "\n--- GESTION MATIERES ---\n";
        cout << "1. Afficher matieres\n";
        cout << "2. Ajouter matiere\n";
        cout << "3. Modifier matiere\n";
        cout << "4. Supprimer matiere\n";
        cout << "0. Retour\n";
        cout << "Choix: "; cin >> choix;
        switch (choix) {
        case 1: afficherMatieres(con); break;
        case 2: ajouterMatiere(con);   break;
        case 3: modifierMatiere(con);  break;
        case 4: supprimerMatiere(con); break;
        }
    } while (choix != 0);
}

void ajouterNote(sql::Connection* con) {
    afficherEtudiants(con);
    int idEtu;
    cout << "\nID Etudiant: "; cin >> idEtu;

    afficherMatieres(con);
    int idMat;
    cout << "\nID Matiere: "; cin >> idMat;

    double noteVal;
    cout << "Note (0-20): "; cin >> noteVal;

    if (noteVal < 0 || noteVal > 20) {
        cout << "Erreur : note entre 0 et 20 uniquement.\n";
        return;
    }

    sql::PreparedStatement* check = con->prepareStatement(
        "SELECT COUNT(*) FROM note WHERE id_etudiant=? AND id_matiere=?"
    );
    check->setInt(1, idEtu);
    check->setInt(2, idMat);
    sql::ResultSet* rs = check->executeQuery();
    rs->next();
    int existe = rs->getInt(1);
    delete rs;
    delete check;

    if (existe > 0) {
        cout << "Erreur : une note existe deja pour cet etudiant et cette matiere.\n";
        cout << "Utilisez l'option Modifier pour la changer.\n";
        return;
    }

    sql::PreparedStatement* prep = con->prepareStatement(
        "INSERT INTO note(id_etudiant, id_matiere, note) VALUES (?,?,?)"
    );
    prep->setInt(1, idEtu);
    prep->setInt(2, idMat);
    prep->setDouble(3, noteVal);
    prep->execute();
    delete prep;
    cout << "Note ajoutee. Moyenne recalculee par le trigger.\n";
    afficherEtudiants(con);
}

void modifierNote(sql::Connection* con) {
    afficherNotes(con);
    int idEtu, idMat;
    double noteVal;
    cout << "\nID Etudiant: ";   cin >> idEtu;
    cout << "ID Matiere: ";    cin >> idMat;
    cout << "Nouvelle note (0-20): "; cin >> noteVal;

    if (noteVal < 0 || noteVal > 20) {
        cout << "Erreur : note entre 0 et 20 uniquement.\n";
        return;
    }

    sql::PreparedStatement* prep = con->prepareStatement(
        "UPDATE note SET note=? WHERE id_etudiant=? AND id_matiere=?"
    );
    prep->setDouble(1, noteVal);
    prep->setInt(2, idEtu);
    prep->setInt(3, idMat);
    prep->execute();
    delete prep;
    cout << "Note modifiee. Moyenne recalculee par le trigger.\n";
    afficherEtudiants(con);
}

void supprimerNote(sql::Connection* con) {
    afficherNotes(con);
    int idEtu, idMat;
    cout << "\nID Etudiant: "; cin >> idEtu;
    cout << "ID Matiere: ";  cin >> idMat;

    sql::PreparedStatement* prep = con->prepareStatement(
        "DELETE FROM note WHERE id_etudiant=? AND id_matiere=?"
    );
    prep->setInt(1, idEtu);
    prep->setInt(2, idMat);
    prep->execute();
    delete prep;
    cout << "Note supprimee. Moyenne recalculee par le trigger.\n";
    afficherEtudiants(con);
}

void menuNotes(sql::Connection* con) {
    int choix = 0;
    do {
        cout << "\n--- GESTION NOTES ---\n";
        cout << "1. Afficher notes\n";
        cout << "2. Ajouter note\n";
        cout << "3. Modifier note\n";
        cout << "4. Supprimer note\n";
        cout << "0. Retour\n";
        cout << "Choix: "; cin >> choix;
        switch (choix) {
        case 1: afficherNotes(con);   break;
        case 2: ajouterNote(con);     break;
        case 3: modifierNote(con);    break;
        case 4: supprimerNote(con);   break;
        }
    } while (choix != 0);
}

int main() {
    string user;
    cout << "Nom utilisateur: ";
    cin >> user;

    try {
        sql::mysql::MySQL_Driver* driver = sql::mysql::get_mysql_driver_instance();
        sql::Connection* con = driver->connect("tcp://127.0.0.1:3306", "root", "2014");
        con->setSchema("gestion_notes");

        sql::PreparedStatement* prepUser = con->prepareStatement("SET @current_user=?");
        prepUser->setString(1, user);
        prepUser->execute();
        delete prepUser;

        int choix = 0;
        do {
            cout << "\n========== MENU PRINCIPAL ==========\n";
            cout << "1. Gestion des Etudiants\n";
            cout << "2. Gestion des Matieres\n";
            cout << "3. Gestion des Notes\n";
            cout << "4. Afficher Journal d'Audit\n";
            cout << "0. Quitter\n";
            cout << "====================================\n";
            cout << "Choix: ";
            cin >> choix;

            switch (choix) {
            case 1: menuEtudiants(con); break;
            case 2: menuMatieres(con);  break;
            case 3: menuNotes(con);     break;
            case 4: afficherAudit(con); break;
            }

        } while (choix != 0);

        delete con;

    }
    catch (sql::SQLException& e) {
        cout << "Erreur SQL: " << e.what() << endl;
    }

    return 0;
}
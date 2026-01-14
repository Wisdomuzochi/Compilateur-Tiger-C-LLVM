// Fichier: test.cc

int main() {
    // 1. Créer un pointeur qui pointe vers "rien" (l'adresse 0 ou nullptr)
    int *p = nullptr;

    // 2. Essayer d'écrire une valeur à cette adresse mémoire invalide
    // Le système d'exploitation va interdire
    // l'accès et arrêter le programme.
    // C'est la "faute de segmentation".
    *p = 42;

    // Le programme n'arrivera jamais ici
    return 0;
}
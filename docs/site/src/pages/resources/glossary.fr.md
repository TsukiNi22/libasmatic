+++
title = "Glossaire"
summary = "Les mots de cette documentation, en une phrase chacun."
keywords = "glossaire mots définition abi auxv tcb tls pie elf libc"
+++

## Mots {#words}

| Mot | Sens |
|---|---|
| ABI | Les règles que deux codes compilés suivent pour s'appeler |
| auxv | Vecteur auxiliaire : informations données par le noyau au démarrage du programme |
| Canari | Nombre secret sur la pile, vérifié pour détecter un débordement |
| ELF | Le format des programmes et bibliothèques sous Linux |
| `fs` | Registre qui pointe sur les données du thread courant |
| libc | La bibliothèque C habituelle, que libasmatic remplace |
| PIE | Programme qui peut être chargé à n'importe quelle adresse |
| Pruned | La bibliothèque sans `_start` |
| `_start` | Le premier code d'un programme, avant `main` |
| TCB | Bloc de contrôle du thread : ce que `fs` pointe |
| TLS | Stockage local au thread : les variables `thread_local` |

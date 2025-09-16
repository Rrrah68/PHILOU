# 📊 Schéma de Fonctionnement - Projet Philosophes

## 🏗️ Architecture Générale

```
┌─────────────────────────────────────────────────────────────────────┐
│                           MAIN PROCESS                              │
├─────────────────────────────────────────────────────────────────────┤
│                                                                     │
│  ┌─────────────┐    ┌─────────────┐    ┌─────────────┐              │
│  │    INIT     │    │   THREADS   │    │   MONITOR   │              │
│  │             │    │             │    │             │              │
│  │ • Data      │───▶│ • Philos    │    │ • Deaths    │              │
│  │ • Philos    │    │ • Routines  │    │ • Meals     │              │
│  │ • Mutexes   │    │             │    │             │              │
│  └─────────────┘    └─────────────┘    └─────────────┘              │
│                                                                     │
└─────────────────────────────────────────────────────────────────────┘
```

## 🔄 Flux d'Exécution Principal

```mermaid
graph TD
    A[Démarrage] --> B[Validation arguments]
    B --> C[init_data]
    C --> D[init_philos]
    D --> E[Création threads]
    E --> F[Launch Monitor]
    F --> G{Monitor Loop}
    G -->|Mort détectée| H[Stop tous threads]
    G -->|Quota atteint| H
    G -->|Continue| G
    H --> I[Attendre threads]
    I --> J[Cleanup]
    J --> K[Fin]
```

## 🧠 Structure des Données

```
┌──────────────────────────────────────────────────────────────┐
│                        t_data                                │
├──────────────────────────────────────────────────────────────┤
│ • n_philo: 5                                                 │
│ • time_to_die: 800ms                                         │
│ • time_to_eat: 200ms                                         │
│ • time_to_sleep: 200ms                                       │
│ • must_eat: -1 (optionnel)                                   │
│ • stop: 0/1 (flag d'arrêt)                                   │
│ • start_time: timestamp                                      │
│                                                              │
│ ┌────────────────┐  ┌────────────────┐  ┌────────────────┐   │
│ │   MUTEXES      │  │   PHILOSOPHES  │  │   FOURCHETTES  │   │
│ │                │  │                │  │                │   │
│ │ • print_lock   │  │ • philos[0]    │  │ • forks[0]     │   │
│ │ • stop_lock    │  │ • philos[1]    │  │ • forks[1]     │   │
│ │                │  │ • philos[2]    │  │ • forks[2]     │   │
│ │                │  │ • philos[3]    │  │ • forks[3]     │   │
│ │                │  │ • philos[4]    │  │ • forks[4]     │   │
│ └────────────────┘  └────────────────┘  └────────────────┘   │
└──────────────────────────────────────────────────────────────┘
```

## 🍽️ Disposition des Philosophes (Table Circulaire)

```
                    Fourchette 0
                         │
              Philo 0 ────┴──── Philo 1
                 │                │
         Fourchette 4        Fourchette 1
                 │                │
              Philo 4 ────┬──── Philo 2
                    Fourchette 3
                         │
                      Philo 3
                         │
                    Fourchette 2
```

### Attribution des Fourchettes :
- **Philo 0** : left_fork = &forks[0], right_fork = &forks[4]
- **Philo 1** : left_fork = &forks[1], right_fork = &forks[0]
- **Philo 2** : left_fork = &forks[2], right_fork = &forks[1]
- **Philo 3** : left_fork = &forks[3], right_fork = &forks[2]
- **Philo 4** : left_fork = &forks[4], right_fork = &forks[3]

## 🔄 Cycle de Vie d'un Philosophe

```
┌─────────────────────────────────────────────────────────────┐
│                    ROUTINE PHILOSOPHE                      │
│                                                             │
│  ┌─────────────┐                                           │
│  │   DÉMARRAGE │                                           │
│  └──────┬──────┘                                           │
│         │                                                  │
│         ▼                                                  │
│  ┌─────────────┐    Si philo pair: attendre 1ms           │
│  │   ATTENTE   │                                           │
│  └──────┬──────┘                                           │
│         │                                                  │
│         ▼                                                  │
│  ┌─────────────┐                                           │
│  │ BOUCLE PRIN-│◄──────────────────────────┐               │
│  │    CIPALE   │                           │               │
│  └──────┬──────┘                           │               │
│         │                                  │               │
│         ▼                                  │               │
│  ┌─────────────┐    ┌─────────────┐        │               │
│  │   VÉRIFIER  │───▶│    STOP?    │────────┼───────────────┤
│  │    STOP     │    │ QUOTA OK?   │        │               │
│  └─────────────┘    └──────┬──────┘        │               │
│                            │ Non           │               │
│                            ▼               │               │
│                     ┌─────────────┐        │               │
│                     │   PRENDRE   │        │               │
│                     │ FOURCHETTES │        │               │
│                     └──────┬──────┘        │               │
│                            ▼               │               │
│                     ┌─────────────┐        │               │
│                     │   MANGER    │        │               │
│                     │ (time_to_eat)│       │               │
│                     └──────┬──────┘        │               │
│                            ▼               │               │
│                     ┌─────────────┐        │               │
│                     │   LIBÉRER   │        │               │
│                     │ FOURCHETTES │        │               │
│                     └──────┬──────┘        │               │
│                            ▼               │               │
│                     ┌─────────────┐        │               │
│                     │   DORMIR    │        │               │
│                     │(time_to_sleep)│      │               │
│                     └──────┬──────┘        │               │
│                            ▼               │               │
│                     ┌─────────────┐        │               │
│                     │   PENSER    │        │               │
│                     │  (courte    │        │               │
│                     │   pause)    │        │               │
│                     └──────┬──────┘        │               │
│                            └───────────────┘               │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

## 🔒 Gestion des Deadlocks

```
┌─────────────────────────────────────────────────────────────┐
│              STRATÉGIE ANTI-DEADLOCK                       │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  PHILOSOPHES PAIRS (0, 2, 4) :                             │
│  ┌─────────────┐    ┌─────────────┐                        │
│  │  1. Prendre │───▶│  2. Prendre │                        │
│  │ fourchette  │    │ fourchette  │                        │
│  │   DROITE    │    │   GAUCHE    │                        │
│  └─────────────┘    └─────────────┘                        │
│                                                             │
│  PHILOSOPHES IMPAIRS (1, 3) :                              │
│  ┌─────────────┐    ┌─────────────┐                        │
│  │  1. Prendre │───▶│  2. Prendre │                        │
│  │ fourchette  │    │ fourchette  │                        │
│  │   GAUCHE    │    │   DROITE    │                        │
│  └─────────────┘    └─────────────┘                        │
│                                                             │
│  + DÉLAI INITIAL pour philosophes pairs : 1ms              │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

## 👁️ Système de Monitoring

```
┌─────────────────────────────────────────────────────────────┐
│                      MONITOR THREAD                        │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  ┌─────────────┐                                           │
│  │ BOUCLE CONT-│◄──────────────────────────┐               │
│  │    INUE     │                           │               │
│  └──────┬──────┘                           │               │
│         │                                  │               │
│         ▼                                  │               │
│  ┌─────────────┐                           │               │
│  │  ATTENDRE   │                           │               │
│  │    1ms      │                           │               │
│  └──────┬──────┘                           │               │
│         │                                  │               │
│         ▼                                  │               │
│  ┌─────────────┐    ┌─────────────┐        │               │
│  │ VÉRIFIER    │───▶│  PHILOSOPHE │────────┼───────────────┤
│  │ DÉCÈS DE    │    │   MORT?     │ Non    │               │
│  │ CHAQUE PHILO│    │             │        │               │
│  └─────────────┘    └──────┬──────┘        │               │
│                            │ Oui           │               │
│                            ▼               │               │
│                     ┌─────────────┐        │               │
│                     │   ARRÊTER   │        │               │
│                     │     TOUT    │        │               │
│                     └─────────────┘        │               │
│                                            │               │
│  ┌─────────────┐    ┌─────────────┐        │               │
│  │ VÉRIFIER    │───▶│ QUOTA REPAS │────────┘               │
│  │   QUOTA     │    │  ATTEINT?   │ Non                    │
│  │   REPAS     │    │             │                        │
│  └─────────────┘    └──────┬──────┘                        │
│                            │ Oui                           │
│                            ▼                               │
│                     ┌─────────────┐                        │
│                     │   ARRÊTER   │                        │
│                     │     TOUT    │                        │
│                     └─────────────┘                        │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

## 🧵 Synchronisation des Threads

```
┌─────────────────────────────────────────────────────────────┐
│                    MUTEXES UTILISÉS                        │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  🍴 FORKS[N] : Un mutex par fourchette                     │
│  │   └─ Évite que 2 philosophes prennent la même          │
│  │      fourchette simultanément                           │
│                                                             │
│  🖨️  PRINT_LOCK : Mutex pour l'affichage                   │
│  │   └─ Évite que les messages se mélangent                │
│                                                             │
│  🛑 STOP_LOCK : Mutex pour le flag d'arrêt                │
│  │   └─ Synchronise l'arrêt entre monitor et philosophes   │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

## 📤 Format de Sortie

```
[timestamp_ms] [philo_id] [action]

Exemples :
0 1 has taken a fork
0 1 has taken a fork  
0 1 is eating
200 1 is sleeping
400 1 is thinking
401 2 has taken a fork
...
```

## ⚠️ Cas Particuliers

### Philosophe Unique
```
┌─────────────────────────────────────────┐
│        CAS SPÉCIAL : 1 PHILOSOPHE       │
├─────────────────────────────────────────┤
│                                         │
│  1. Prend une fourchette                │
│  2. Affiche "has taken a fork"          │
│  3. Attend time_to_die                  │
│  4. Meurt automatiquement               │
│                                         │
│  (Impossible de manger avec 1 seule     │
│   fourchette)                          │
└─────────────────────────────────────────┘
```

Ce schéma vous donne une vue d'ensemble complète du fonctionnement du projet !
/*
 * 12_grafi.cpp
 * Codice dei lucidi 12_Grafi.pptx
 *
 * Compilazione: g++ -std=c++17 -Wall -Wextra -pedantic 12_grafi.cpp -o 12_grafi
 * Esecuzione:   ./12_grafi
 *
 * Il main esegue gli esempi dei lucidi senza richiedere file di input.
 * Per provare altri grafi si possono usare leggiGrafo(),
 * leggiGrafoOrientato() e leggiGrafoPesato() al posto dei caricamenti.
 * I file contengono N M e poi M righe u v, oppure u v peso.
 * I nodi sono numerati da 0 a N-1; non sono previsti cappi o duplicati.
 *
 * Come nei lucidi, (u,v) indica anche un arco non orientato quando
 * il contesto e' non orientato. La classificazione a quattro tipi e
 * DFS_mod riguardano invece soltanto grafi orientati.
 */

#include <algorithm>
#include <cmath>     // isfinite, per controllare i pesi letti da file
#include <fstream>   // ifstream, lettura da file
#include <iostream>
#include <limits>
#include <list>      // coda FIFO della BFS
#include <queue>     // priority_queue di Dijkstra
#include <utility>   // pair
#include <vector>    // liste di adiacenza
using namespace std;

/*** RAPPRESENTAZIONI: MATRICE E LISTE DI ADIACENZA ***/

using Matrice = vector<vector<int>>;
Matrice creaMatrice(int n) {
    return Matrice(n, vector<int>(n, 0));
}
void aggiungiArcoMatrice(Matrice& A, int u, int v,
                        bool orientato = false) {
    A[u][v] = 1;
    if (!orientato)
        A[v][u] = 1;
}

using Grafo = vector<vector<int>>;
void aggiungiArco(Grafo& G, int u, int v,
                  bool orientato = false) {
    G[u].push_back(v);
    if (!orientato)
        G[v].push_back(u);
}

Grafo grafoGuida(bool ordinato = true) {
    Grafo G(8);
    aggiungiArco(G, 0, 1);
    aggiungiArco(G, 0, 2);
    aggiungiArco(G, 0, 3);
    aggiungiArco(G, 0, 5);
    aggiungiArco(G, 1, 2);
    aggiungiArco(G, 3, 4);
    aggiungiArco(G, 3, 6);
    aggiungiArco(G, 4, 5);
    aggiungiArco(G, 4, 7);
    aggiungiArco(G, 5, 6);
    aggiungiArco(G, 5, 7);
    if (ordinato) {
        for (auto& vicini : G)
            sort(vicini.begin(), vicini.end());
    }
    return G;
}

using GrafoPesato = vector<vector<pair<int, double>>>;
void aggiungiArcoPesato(GrafoPesato& G, int u, int v,
                       double peso, bool orientato = false) {
    G[u].push_back({v, peso});
    if (!orientato)
        G[v].push_back({u, peso});
}

/*** DATI CONDIVISI DALLE VISITE ***/

constexpr int MAXN = 1000;
vector<int> adj[MAXN];
bool visitato[MAXN];
int N, M;
int padreDFS[MAXN];

void caricaGrafoGuida(bool ordinato = true) {
    auto G = grafoGuida(ordinato);
    N = 8;
    M = 11;
    for (int u = 0; u < N; ++u)
        adj[u] = G[u];
}

/*** VISITA DFS E DFS TREE ***/

void DFSric(int u) {
    visitato[u] = true;
    for (auto v : adj[u])
        if (!visitato[v]) {
            cout << "(" << u << ", " << v << ")" << endl;
            padreDFS[v] = u;
            DFSric(v);
        }
}

void DFS() {
    for (auto u = 0; u < N; ++u) {
        visitato[u] = false;
        padreDFS[u] = -1;
    }
    for (auto u = 0; u < N; ++u)
        if (!visitato[u]) {
            padreDFS[u] = u;
            DFSric(u);
        }
}

/*** COMPONENTI CONNESSE: SOLO GRAFI NON ORIENTATI ***/

int componente[MAXN];
void assegnaComponente(int u, int id) {
    componente[u] = id;
    for (auto v : adj[u])
        if (componente[v] == -1)
            assegnaComponente(v, id);
}

int componentiConnesse() {
    for (auto u = 0; u < N; ++u)
        componente[u] = -1;
    int numero = 0;
    for (auto u = 0; u < N; ++u)
        if (componente[u] == -1) {
            assegnaComponente(u, numero);
            ++numero;
        }
    return numero;
}

/*** CLASSIFICAZIONE DFS: SOLO GRAFI ORIENTATI ***/

// Dati aggiuntivi rispetto alla DFS di base
bool incorso[MAXN];
int ingresso[MAXN], uscita[MAXN], tempo;
void DFSric_classifica(int u) {
    visitato[u] = incorso[u] = true;
    ingresso[u] = tempo++;
    for (auto v : adj[u]) {
        if (!visitato[v]) {
            cout << "tree: " << u << " " << v << endl;
            padreDFS[v] = u;
            DFSric_classifica(v);
        } else if (incorso[v]) {
            cout << "back: " << u << " " << v << endl;
        } else if (ingresso[u] < ingresso[v]) {
            cout << "forward: " << u << " " << v << endl;
        } else {
            cout << "cross: " << u << " " << v << endl;
        }
    }
    incorso[u] = false;
    uscita[u] = tempo++;
}

void DFS_classifica() {
    tempo = 0;
    for (auto u = 0; u < N; ++u)
        visitato[u] = incorso[u] = false;
    for (auto u = 0; u < N; ++u)
        if (!visitato[u]) {
            padreDFS[u] = u;
            DFSric_classifica(u);
        }
}

/*** VISITA BFS, DISTANZE E BFS TREE ***/

int distanza_da_s[MAXN];
int padreBFS[MAXN];
void BFS(int s) {
    for (auto u = 0; u < N; ++u) {
        visitato[u] = false;
        distanza_da_s[u] = padreBFS[u] = -1;
    }
    list<int> coda;
    coda.push_back(s);
    visitato[s] = true;
    distanza_da_s[s] = 0;
    padreBFS[s] = s;

    while (!coda.empty()) {
        auto u = coda.front();
        coda.pop_front();
        for (auto v : adj[u])
            if (!visitato[v]) {
                cout << "(" << u << ", " << v << ")" << endl;
                coda.push_back(v);
                visitato[v] = true;
                distanza_da_s[v] = distanza_da_s[u] + 1;
                padreBFS[v] = u;
            }
    }
}

// Da chiamare dopo BFS(s), sullo stesso grafo e con indici validi.
vector<int> camminoBFS(int s, int t) {
    if (distanza_da_s[t] == -1)
        return {};
    vector<int> cammino;
    for (int v = t; v != s; v = padreBFS[v])
        cammino.push_back(v);
    cammino.push_back(s);
    reverse(cammino.begin(), cammino.end());
    return cammino;
}

/*** CICLI NEI GRAFI NON ORIENTATI ***/

bool cicloNonOrientatoRic(int u, int padre) {
    visitato[u] = true;
    for (auto v : adj[u]) {
        if (!visitato[v]) {
            if (cicloNonOrientatoRic(v, u))
                return true;
        } else if (v != padre) {
            return true;
        }
    }
    return false;
}

bool haCicloNonOrientato() {
    for (auto u = 0; u < N; ++u)
        visitato[u] = false;
    for (auto u = 0; u < N; ++u)
        if (!visitato[u] && cicloNonOrientatoRic(u, -1))
            return true;
    return false;
}

/*** DFS MODIFICATA: CICLI ORIENTATI E ORDINAMENTO TOPOLOGICO ***/

// incorso e' gia' dichiarato nel listato di classificazione
bool aciclico;
int topologico[MAXN], ordine[MAXN], contatore;

void DFSric_mod(int u) {
    visitato[u] = incorso[u] = true;
    for (auto v : adj[u]) {
        if (incorso[v])
            aciclico = false;
        if (!visitato[v]) {
            DFSric_mod(v);
        }
    }
    incorso[u] = false;
    topologico[u] = contatore--;
}

void DFS_mod() {
    contatore = N - 1;
    aciclico = true;
    for (auto u = 0; u < N; ++u)
        visitato[u] = incorso[u] = false;
    for (auto u = 0; u < N; ++u)
        if (!visitato[u]) {
            DFSric_mod(u);
        }

    if (aciclico) {
        for (auto u = 0; u < N; ++u)
            ordine[topologico[u]] = u;
        for (auto i = 0; i < N; ++i)
            cout << ordine[i] << " ";
        cout << endl;
    }
}

/*** CAMMINI MINIMI: DIJKSTRA CON SCANSIONE ***/

const double INF = numeric_limits<double>::infinity();
vector<pair<int, double>> adjPesata[MAXN];
double dist[MAXN];
int pred[MAXN];
bool definitivo[MAXN];

// Sorgente valida: 0 <= s < N <= MAXN; pesi finiti non negativi.
// Come nei lucidi, assumiamo somme rappresentabili nel tipo double.
void inizializzaDijkstra(int s) {
    for (auto v = 0; v < N; ++v) {
        dist[v] = INF;
        pred[v] = -1;
        definitivo[v] = false;
    }
    dist[s] = 0;
    pred[s] = s;
}

void Dijkstra(int s) {
    inizializzaDijkstra(s);
    for (auto passo = 0; passo < N; ++passo) {
        int u = -1;
        for (auto v = 0; v < N; ++v)
            if (!definitivo[v] &&
                (u == -1 || dist[v] < dist[u]))
                u = v;
        if (u == -1 || dist[u] == INF)
            break;
        definitivo[u] = true;
        if (u != s)
            cout << "(" << pred[u] << ", " << u << ")" << endl;

        for (const auto& arco : adjPesata[u]) {
            int v = arco.first;
            double candidato = dist[u] + arco.second;
            if (!definitivo[v] && candidato < dist[v]) {
                dist[v] = candidato;
                pred[v] = u;
            }
        }
    }
}

void caricaEsempioDijkstra() {
    N = 5;
    M = 10;
    for (auto u = 0; u < N; ++u)
        adjPesata[u].clear();
    adjPesata[0] = {{1, 5}, {2, 2}, {3, 3}, {4, 4}};
    adjPesata[1] = {};
    adjPesata[2] = {{1, 2}, {3, 2}, {4, 1}};
    adjPesata[3] = {{2, 1}, {4, 2}};
    adjPesata[4] = {{1, 1}};
}

// Da chiamare dopo Dijkstra(s) o DijkstraHeap(s), con la stessa sorgente.
vector<int> camminoDijkstra(int s, int t) {
    if (dist[t] == INF)
        return {};
    vector<int> cammino;
    for (int v = t; v != s; v = pred[v])
        cammino.push_back(v);
    cammino.push_back(s);
    reverse(cammino.begin(), cammino.end());
    return cammino;
}

/*** DIJKSTRA CON PRIORITY_QUEUE E DISTANZE CAMBIATE DI SEGNO ***/

void DijkstraHeap(int s) {
    inizializzaDijkstra(s);
    using Voce = pair<double, int>;  // {-distanza, nodo}
    priority_queue<Voce> coda;
    coda.push({0, s});
    while (!coda.empty()) {
        auto voce = coda.top();
        coda.pop();
        double d = -voce.first;  // distanza
        int u = voce.second;     // nodo
        if (definitivo[u] || d != dist[u])
            continue;

        definitivo[u] = true;
        if (u != s)
            cout << "(" << pred[u] << ", " << u << ")" << endl;
        for (const auto& arco : adjPesata[u]) {
            int v = arco.first;
            double candidato = dist[u] + arco.second;
            if (!definitivo[v] && candidato < dist[v]) {
                dist[v] = candidato;
                pred[v] = u;
                coda.push({-dist[v], v});
            }
        }
    }
}

/*** LETTURA DA FILE: STESSO FORMATO DI grafi.cpp ***/

// Il valore di ritorno segnala se la lettura e' riuscita.
// Le liste precedenti vengono svuotate, per poter caricare piu' esempi.
bool leggiGrafo(const char* nomeFile = "input.txt", bool orientato = false) {
    ifstream input(nomeFile);
    if (!(input >> N >> M) || N < 0 || N > MAXN || M < 0) {
        cerr << "Impossibile leggere N e M da " << nomeFile << endl;
        return false;
    }
    for (auto& vicini : adj)
        vicini.clear();
    for (auto i = 0; i < M; ++i) {
        int u, v;
        if (!(input >> u >> v) || u < 0 || u >= N || v < 0 || v >= N) {
            cerr << "Arco non valido nel file " << nomeFile << endl;
            return false;
        }
        adj[u].push_back(v);
        if (!orientato)
            adj[v].push_back(u);
    }
    // L'ordinamento riproduce la convenzione degli esempi nei lucidi.
    for (auto u = 0; u < N; ++u)
        sort(adj[u].begin(), adj[u].end());
    return true;
}

bool leggiGrafoOrientato(const char* nomeFile = "input_orientato.txt") {
    return leggiGrafo(nomeFile, true);
}

// Dijkstra richiede pesi finiti non negativi e somme rappresentabili.
bool leggiGrafoPesato(const char* nomeFile = "input_pesato.txt", //char* ?
                     bool orientato = true) {
    ifstream input(nomeFile);
    if (!(input >> N >> M) || N < 0 || N > MAXN || M < 0) {
        cerr << "Impossibile leggere N e M da " << nomeFile << endl;
        return false;
    }
    for (auto& vicini : adjPesata)
        vicini.clear();
    for (auto i = 0; i < M; ++i) {
        int u, v;
        double peso;
        if (!(input >> u >> v >> peso) ||
            u < 0 || u >= N || v < 0 || v >= N ||
            !isfinite(peso) || peso < 0) {
            cerr << "Arco o peso non valido nel file " << nomeFile << endl;
            return false;
        }
        adjPesata[u].push_back({v, peso});
        if (!orientato)
            adjPesata[v].push_back({u, peso});
    }
    for (auto u = 0; u < N; ++u)
        sort(adjPesata[u].begin(), adjPesata[u].end());
    return true;
}

/*** ALTRI GRAFI DEGLI ESEMPI NEI LUCIDI ***/

// Copia nelle variabili globali un grafo con liste gia' costruite.
// Come per gli altri caricamenti negli array, G ha al piu' MAXN nodi.
void caricaGrafo(const Grafo& G, bool orientato = false) {
    N = static_cast<int>(G.size());
    M = 0;
    for (auto& vicini : adj)
        vicini.clear();
    for (auto u = 0; u < N; ++u) {
        adj[u] = G[u];
        sort(adj[u].begin(), adj[u].end());
        M += static_cast<int>(adj[u].size());
    }
    if (!orientato)
        M /= 2;
}

void caricaEsempioOrientato() {
    Grafo G(6);
    aggiungiArco(G, 0, 1, true);
    aggiungiArco(G, 0, 3, true);
    aggiungiArco(G, 1, 2, true);
    aggiungiArco(G, 1, 3, true);
    aggiungiArco(G, 1, 4, true);
    aggiungiArco(G, 2, 4, true);
    aggiungiArco(G, 3, 2, true);
    aggiungiArco(G, 3, 5, true);
    aggiungiArco(G, 4, 5, true);
    aggiungiArco(G, 5, 2, true);
    caricaGrafo(G, true);
}

void caricaEsempioDAG() {
    Grafo G(6);
    aggiungiArco(G, 0, 1, true);
    aggiungiArco(G, 0, 2, true);
    aggiungiArco(G, 1, 3, true);
    aggiungiArco(G, 2, 3, true);
    aggiungiArco(G, 2, 4, true);
    aggiungiArco(G, 3, 5, true);
    aggiungiArco(G, 4, 5, true);
    caricaGrafo(G, true);
}

/*** STAMPA DEI RISULTATI, SEPARATA DAGLI ALGORITMI ***/

void stampaGrafo(bool orientato = false) {
    cout << "GRAFO " << (orientato ? "orientato" : "non orientato")
         << ": N = " << N << ", M = " << M << endl;
    cout << "liste di adiacenza" << endl;
    for (auto u = 0; u < N; ++u) {
        cout << u << ": ";
        for (auto v : adj[u])
            cout << v << " ";
        cout << endl;
    }
    cout << endl;
}

void stampaCammino(const vector<int>& cammino) {
    if (cammino.empty()) {
        cout << "nessun cammino" << endl;
        return;
    }
    for (auto v : cammino)
        cout << v << " ";
    cout << endl;
}

void stampaDistanzeBFS(int s) {
    cout << "distanze da s = " << s << endl;
    for (auto u = 0; u < N; ++u)
        cout << u << " : " << distanza_da_s[u]
             << ", padre = " << padreBFS[u] << endl;
}

void stampaRisultatoDijkstra() {
    cout << "nodo : distanza, predecessore" << endl;
    for (auto v = 0; v < N; ++v) {
        cout << v << " : ";
        if (dist[v] == INF)
            cout << "infinito";
        else
            cout << dist[v];
        cout << ", " << pred[v] << endl;
    }
}

/*** MAIN: ESEMPI RIPRODUCIBILI DEI LUCIDI ***/

int main() {
    // 1. Grafo guida non orientato: DFS, componenti, cicli e BFS.
    caricaGrafoGuida();
    // In alternativa: if (!leggiGrafo()) return 1;
    stampaGrafo();
    cout << "DFS: archi del DFS tree" << endl;
    DFS();
    cout << "padri DFS" << endl;
    for (auto u = 0; u < N; ++u)
        cout << u << " : " << padreDFS[u] << endl;
    cout << "componenti connesse = " << componentiConnesse() << endl;
    cout << (haCicloNonOrientato() ? "ciclico" : "aciclico") << endl;
    // BFS(s) richiede un grafo non vuoto e una sorgente valida.
    if (N > 0) {
        cout << "BFS da 0: archi del BFS tree" << endl;
        BFS(0);
        stampaDistanzeBFS(0);
        cout << "cammino BFS da 0 a " << N - 1 << ": ";
        stampaCammino(camminoBFS(0, N - 1));
    }

    // 2. Esempio orientato: tree, back, forward e cross.
    cout << "\nCLASSIFICAZIONE DFS DEL GRAFO ORIENTATO" << endl;
    caricaEsempioOrientato();
    // In alternativa: if (!leggiGrafoOrientato()) return 1;
    stampaGrafo(true);
    DFS_classifica();
    cout << "tempi logici: nodo : ingresso, uscita" << endl;
    for (auto u = 0; u < N; ++u)
        cout << u << " : " << ingresso[u] << ", " << uscita[u] << endl;
    DFS_mod();
    cout << (aciclico ? "aciclico" : "ciclico") << endl;

    // 3. DAG: DFS_mod stampa l'ordinamento solo se aciclico e' vero.
    cout << "\nORDINAMENTO TOPOLOGICO DEL DAG" << endl;
    caricaEsempioDAG();
    stampaGrafo(true);
    DFS_mod();

    // 4. Grafo pesato orientato: due implementazioni di Dijkstra.
    cout << "\nDIJKSTRA CON SCANSIONE: archi dell'albero" << endl;
    caricaEsempioDijkstra();
    // In alternativa: if (!leggiGrafoPesato()) return 1;
    if (N > 0) {
        int t = (N > 1 ? 1 : 0); // destinazione dell'esempio nei lucidi
        Dijkstra(0);
        stampaRisultatoDijkstra();
        cout << "cammino minimo da 0 a " << t << ": ";
        stampaCammino(camminoDijkstra(0, t));
        cout << "\nDIJKSTRA CON PRIORITY_QUEUE: archi dell'albero" << endl;
        DijkstraHeap(0);
        stampaRisultatoDijkstra();
        cout << "cammino minimo da 0 a " << t << ": ";
        stampaCammino(camminoDijkstra(0, t));
    }
    return 0;
}

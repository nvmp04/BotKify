#include "MusicGraph.h"

// =============================================================================
// PRIVATE HELPER METHODS
// =============================================================================

int MusicGraph::getSongIndex(const string& id) const {
    // TODO: Implement linear search to find the index of a song by its ID
    for (int i = 0; i < (int)songsList.size(); ++i) {
        if (songsList[i].id == id) return i;
    }
    return -1;
}
bool MusicGraph::isVisited(const string& id, const vector<string>& visitedList) const {
    // TODO: Check if the given ID exists in the visitedList
    for (int i = 0; i < (int)visitedList.size(); ++i) {
        if (visitedList[i] == id) return true;
    }
    return false;
}

// =============================================================================
// PUBLIC METHODS
// =============================================================================

void MusicGraph::addSong(const string& id, const string& title, const string& artist, const string& genre) {
    // TODO: Add a new song to the system and add its ID as a vertex in the graph
    if (getSongIndex(id) != -1) return;

    Song s;
    s.id = id;
    s.title = title;
    s.artist = artist;
    s.genre = genre;

    SongEntry entry;
    entry.id = id;
    entry.data = s;

    songsList.push_back(entry);
    addVertex(id);
}

void MusicGraph::printSongInfo(const string& id) const {
    // TODO: Print the song information in the required format

    int idx = getSongIndex(id);
    if (idx == -1) return;
    const Song& s = songsList[idx].data;
    cout << "[" << s.id << "] " << s.title << " - " << s.artist;
}

// =============================================================================
// REQUIREMENT 1: Recommend related songs (BFS)
// =============================================================================
void MusicGraph::recommendRelatedSongs(const string& startId) const {
    if (!this->hasVertex(startId)) return;

    cout << "\n[1] SUGGEST RELATED SONGS FOR: ";
    printSongInfo(startId);
    cout << "\n-------------------------------------------------\n";

    // TODO: Implement Breadth-First Search (BFS) to recommend related songs
    vector<string> visited;
    vector<string> customQueue;
    int head = 0;

    visited.push_back(startId);
    customQueue.push_back(startId);

    while (head < (int)customQueue.size()) {
        string current = customQueue[head];
        ++head;

        vector<Edge> neighbors = getNeighbors(current);
        for (int i = 0; i < (int)neighbors.size(); ++i) {
            const string& nbId = neighbors[i].target;
            if (!isVisited(nbId, visited)) {
                visited.push_back(nbId);
                customQueue.push_back(nbId);
                cout << "-> ";
                printSongInfo(nbId);
                cout << "\n";
            }
        }
    }
}

// =============================================================================
// REQUIREMENT 2: Create playlist by clusters (Connected Components using BFS)
// =============================================================================
void MusicGraph::generatePlaylistsByClusters() const {
    cout << "\n[2] CREATE PLAYLIST BY CLUSTERS (CONNECTED COMPONENTS)\n";
    cout << "-------------------------------------------------\n";

    // TODO: Find connected components and print each cluster as a playlist
    vector<string> globalVisited;
    int playlistCount = 0;

    for (int i = 0; i < (int)adjList.size(); ++i) {
        const string& startId = adjList[i].vertex;

        if (isVisited(startId, globalVisited)) continue;

        ++playlistCount;
        cout << "=== Playlist " << playlistCount << " ===\n";

        vector<string> customQueue;
        int head = 0;
        customQueue.push_back(startId);
        globalVisited.push_back(startId);

        while (head < (int)customQueue.size()) {
            string current = customQueue[head];
            ++head;

            cout << "  * ";
            printSongInfo(current);
            cout << "\n";

            vector<Edge> neighbors = getNeighbors(current);
            for (int j = 0; j < (int)neighbors.size(); ++j) {
                const string& nbId = neighbors[j].target;
                if (!isVisited(nbId, globalVisited)) {
                    globalVisited.push_back(nbId);
                    customQueue.push_back(nbId);
                }
            }
        }
    }
}

// =============================================================================
// REQUIREMENT 3: Smooth song transition (Dijkstra's Algorithm)
// =============================================================================
void MusicGraph::findSmoothTransition(const string& startId, const string& endId) const {
    cout << "\n[3] SMOOTHEST TRANSITION (DIJKSTRA)\n";
    cout << "From: "; printSongInfo(startId); cout << "\n";
    cout << "To: "; printSongInfo(endId); cout << "\n";
    cout << "-------------------------------------------------\n";

    int n = this->adjList.size();
    int startIdx = this->getVertexIndex(startId);
    int endIdx = this->getVertexIndex(endId);

    if (startIdx == -1 || endIdx == -1) {
        cout << "Error: Song not found!\n";
        return;
    }

    // TODO: Implement Dijkstra's algorithm to find the shortest path between startId and endId
    const double INF = 999999999.0;
    vector<double> dist(n, INF);
    vector<int>    prev(n, -1);
    vector<bool>   visited(n, false);

    dist[startIdx] = 0.0;

    for (int iter = 0; iter < n; ++iter) {
        int u = -1;
        for (int i = 0; i < n; ++i) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        }

        if (u == -1 || dist[u] == INF) break;

        visited[u] = true;
        if (u == endIdx) break; 
        const vector<Edge>& neighbors = adjList[u].neighbors;
        for (int j = 0; j < (int)neighbors.size(); ++j) {
            int v = getVertexIndex(neighbors[j].target);
            if (v == -1 || visited[v]) continue;
            double newDist = dist[u] + neighbors[j].weight;
            if (newDist < dist[v]) {
                dist[v] = newDist;
                prev[v] = u;
            }
        }
    }

    if (dist[endIdx] == INF) {
        cout << "No transition path between these two songs.\n";
        return;
    }

    vector<string> path;
    for (int cur = endIdx; cur != -1; cur = prev[cur])
        path.push_back(adjList[cur].vertex);

    for (int l = 0, r = (int)path.size() - 1; l < r; ++l, --r) {
        string tmp = path[l]; path[l] = path[r]; path[r] = tmp;
    }

    cout << "-> Total Deviation (Cost): " << dist[endIdx] << "\n";
    cout << "-> Playback Order:\n";
    for (int i = 0; i < (int)path.size(); ++i) {
        cout << "   " << (i + 1) << ". ";
        printSongInfo(path[i]);
        cout << "\n";
    }
}

// =============================================================================
// REQUIREMENT 4: Find the network hub song (In-degree Calculation)
// =============================================================================
void MusicGraph::findMostPopularSong() const {
    cout << "\n[4] FIND NETWORK HUB SONG (IN-DEGREE)\n";
    cout << "-------------------------------------------------\n";

    // TODO: Calculate the in-degree of all vertices and find the one with the maximum value
    int n = (int)adjList.size();
    if (n == 0) return;

    vector<int> inDegree(n, 0);

    for (int i = 0; i < n; ++i) {
        const vector<Edge>& neighbors = adjList[i].neighbors;
        for (int j = 0; j < (int)neighbors.size(); ++j) {
            int targetIdx = getVertexIndex(neighbors[j].target);
            if (targetIdx != -1) {
                inDegree[targetIdx]++;
            }
        }
    }

    int maxIdx = 0;
    for (int i = 1; i < n; ++i) {
        if (inDegree[i] > inDegree[maxIdx]) maxIdx = i;
    }

    cout << "-> Network Hub Song:\n";
    cout << "   ";
    printSongInfo(adjList[maxIdx].vertex);
    cout << "\n";
    cout << "   (In-degree: " << inDegree[maxIdx] << ")\n";
}

// =============================================================================
// REQUIREMENT 5: Detect music loop (DFS Cycle Detection)
// =============================================================================

// DFS recursive helper function
bool MusicGraph::dfsCycleHelper(int idx, vector<bool>& visited, vector<bool>& recursionStack,
                                 vector<int>& parent, bool& found) const {
    // TODO: Implement the recursive DFS logic to detect cycles
    visited[idx] = true;
    recursionStack[idx] = true;

    const vector<Edge>& neighbors = adjList[idx].neighbors;
    for (int i = 0; i < (int)neighbors.size(); ++i) {
        if (found) return true;
        int v = getVertexIndex(neighbors[i].target);
        if (v == -1) continue;

        if (!visited[v]) {
            parent[v] = idx;
            if (dfsCycleHelper(v, visited, recursionStack, parent, found))
                return true;
        }
        else if (recursionStack[v]) {
            vector<string> cycle;
            for (int cur = idx; cur != v; cur = parent[cur])
                cycle.push_back(adjList[cur].vertex);
            cycle.push_back(adjList[v].vertex);
            for (int l = 0, r = (int)cycle.size() - 1; l < r; ++l, --r) {
                string tmp = cycle[l]; cycle[l] = cycle[r]; cycle[r] = tmp;
            }
            cout << "-> Music loop detected!\n";
            cout << "-> Loop:\n";
            for (int j = 0; j < (int)cycle.size(); ++j) {
                cout << "   "; printSongInfo(cycle[j]); cout << "\n";
            }
            cout << "   "; printSongInfo(cycle[0]); cout << "\n";
            found = true;
            return true;
        }
    }

    recursionStack[idx] = false;
    return false;
}

void MusicGraph::detectMusicLoop() const {
    cout << "\n[5] DETECT MUSIC LOOP (DFS CYCLE DETECTION)\n";
    cout << "-------------------------------------------------\n";

    // TODO: Initialize required arrays and start DFS to detect a music loop
    int n = (int)adjList.size();
    vector<bool> visited(n, false);
    vector<bool> recursionStack(n, false);
    vector<int>  parent(n, -1);
    bool found = false;

    for (int i = 0; i < n && !found; ++i) {
        if (!visited[i])
            dfsCycleHelper(i, visited, recursionStack, parent, found);
    }

    if (!found)
        cout << "No music loop detected.\n";
}
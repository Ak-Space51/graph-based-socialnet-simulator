#include <algorithm>
#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <unordered_map>
#include <sstream>

using namespace std;

class Node {
public:
    Node* left;
    Node* right;
    int id;
    string post;
    int height;

    Node(const string& content,  int time) {
        left = right = nullptr;
        height = 0;
        post = content;
        id = time;
    }
};

class AVLTree {
private:
    Node* root;
    int num_posts;

    int get_height(Node* node) {
        if (node == nullptr) return -1;
        return node->height;
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x-> right;

        x-> right = y;
        y->left = T2;

        y->height = max(get_height(y->left), get_height(y->right)) + 1;
        x->height = max(get_height(x->left), get_height(x->right)) + 1;

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(get_height(x->left), get_height(x->right)) + 1;
        y->height = max(get_height(y->left), get_height(y->right)) + 1;

        return y;
    }

    int get_balance(Node* node) {
        if (node == nullptr) return 0;
        return get_height(node->left) - get_height(node->right);
    }

    Node* insert(Node* node,string content, int key) {
        if (node == nullptr) return new Node(content, ++num_posts);

        if (key<node->id) {
            node->left = insert(node->left, content, key);
        }
        else if (key>node->id) {
            node->right = insert(node->right, content, key);
        }

        node->height = 1+max(get_height(node->left), get_height(node->right));

        int balance = get_balance(node);

        //Rebalancing:

        //leftleft
        if (balance > 1 && key < node->left->id) {
            return rightRotate(node);
        }

        //rightright
        if (balance < -1 && key > node->right->id) {
            return leftRotate(node);
        }

        //leftright
        if (balance > 1 && key>node->left->id) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        //rightleft
        if (balance<-1 && key<node->right->id) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    Node* minNode(Node* node) {
        Node* curr = node;
        while (curr->left != nullptr) {
            curr = curr->left;
        }
        return curr;
    }

    Node* deleteNode(Node* root, int key) {
        if (root == nullptr) return root;

        if (key<root->id) {
            root->left = deleteNode(root->left, key);
        }
        else if (key>root->id) {
            root->right = deleteNode(root->right, key);
        }
        else {
            if (root->left == nullptr || root->right == nullptr) {
                Node* temp = root->left ? root->left : root->right;
                if (temp == nullptr) {
                    temp = root;
                    root = nullptr;
                }
                else {
                    *root = *temp;
                    delete temp;
                }
            }
            else {
                Node* temp =minNode(root->right);
                root->id = temp->id;
                root->right = deleteNode(root->right, temp->id);
            }
        }
        root->height = max(get_height(root->left), get_height(root->right)) + 1;
        int balance = get_balance(root);

        //Rebalance
        if (balance > 1 && get_balance(root->left) >= 0)
            return rightRotate(root);

        // Left Right Case
        if (balance > 1 && get_balance(root->left) < 0) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        // Right Right Case
        if (balance < -1 && get_balance(root->right) <= 0)
            return leftRotate(root);

        // Right Left Case
        if (balance < -1 && get_balance(root->right) > 0) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    void deleteTree(Node* root) {
        if (root != nullptr) {
            deleteTree(root->left);
            deleteTree(root->right);
            delete root;
        }
    }

    void descending(Node* node, vector<string> &posts) {
        if (node == nullptr) return;
        descending(node->right, posts);
        posts.push_back(node->post);
        descending(node->left, posts);
    }


public:
    AVLTree() {
        root = nullptr;
        num_posts = 0;
    }
    ~AVLTree() { deleteTree(root);}

    void insert(string content) {
        num_posts++;
        root = insert(root, content, num_posts);
    }

    vector<string> getRecent() {
        vector<string> posts;
        descending(root, posts);
        return posts;
    }

    void output_posts(int N) {
        vector<string> posts = getRecent();
        if (N==-1 || N>num_posts) {
            N = num_posts;
        }

        for (int i =0; i<N; i++) {
            cout<<i+1<<") "<<posts[i]<<endl;
            cout<<"----------------------------------------------------------"<<endl;
        }
    }

    int size() {
        return num_posts;
    }
};


class Graph {
private:
    vector<int> vertices;
    vector<vector<int>> adj;

    unordered_map<string, int> name_to_index;
    unordered_map<int,string> index_to_name;

    unordered_map<int, AVLTree*> user_posts;

    string lower(const string& str) {
        string low = str;
        for (char& c: low) {
            c = tolower(c);
        }
        return low;
    }

    bool isFriend( int u1, int u2) {
        for (int id: adj[u1]) {
            if (id == u2) return true;
        }

        return false;
    }

    int bfs(int u1, int u2) {
        queue<int> q;
        vector<bool> visited(vertices.size(), false);
        vector<int> dist(vertices.size(), -1);
        q.push(u1);
        visited[u1] = true;
        dist[u1] = 0;
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            for (int id: adj[cur]) {
                if (!visited[id]) {
                    q.push(id);
                    visited[id] = true;
                    dist[id] = dist[cur] + 1;
                }
            }
        }
        return dist[u2];
    }
public:
    Graph(){}

    ~Graph() {
        for (auto it: user_posts) {
            delete it.second;
        }
    }

    void addUser(const string& username) {
        string user = lower(username);

        if (name_to_index.find(user) == name_to_index.end()) {
            int id = vertices.size();
            name_to_index[user] = id;
            index_to_name[id] = user;
            vertices.push_back(id);
            adj.resize(vertices.size());

            user_posts[id] = new AVLTree;
        }
    }

    void addFriend(const string& u1, const string& u2) {
        string u1_low = lower(u1);
        string u2_low = lower(u2);
        if (name_to_index.find(u1_low) == name_to_index.end() || name_to_index.find(u2_low) == name_to_index.end()) {
            cout<<"Error in function, try again"<<endl;
            return;
        }

        int id1 = name_to_index[u1_low];
        int id2 = name_to_index[u2_low];

        if (!isFriend(id1, id2)) {
            adj[id1].push_back(id2);
            adj[id2].push_back(id1);
        }
    }

    void listFriends(const string& user) {
        string u = lower(user);
        if (name_to_index.find(u) == name_to_index.end()) {
            return;
        }
        int id = name_to_index[u];
        vector<string> friends;
        for ( int f_id: adj[id]) {
            friends.push_back(index_to_name[f_id]);
        }
        sort(friends.begin(), friends.end());
        cout<<endl;
        cout<<"Displaying "<< user<<"'s friends: "<<endl;
        for (const auto & i : friends) {
            cout <<"=> | "<< i <<" |"<< endl;
        }
        cout<<"----------------------------------------------------------"<<endl;
    }

    void suggestFriends(const string& user, int N) {

        if (N==0) return;

        string u = lower(user);
        if (name_to_index.find(u) == name_to_index.end()) return;

        int id = name_to_index[u];
        vector<int> direct_friends = adj[id];

        unordered_map<string,int> mutuals;

        for ( int f : direct_friends) {
            vector<int> ff = adj[f];

            for (int ffriend: ff) {
                if (ffriend == id || isFriend(ffriend, id)) {
                    continue;
                }
                mutuals[index_to_name[ffriend]]++;
            }
        }
        vector<pair<string,int>> candidates;
        for ( auto mutual: mutuals ) {
            candidates.push_back({mutual.first, mutual.second});
        }

        sort(candidates.begin(), candidates.end(), [](pair<string,int> a, pair<string,int> b) {
            if (a.second != b.second) return a.second > b.second;
            return a.first < b.first;
        });

        if (N>(int)candidates.size()) N = candidates.size();
        cout<<endl;
        cout<<"Following people are suggested, ranked by number of mutual friends: "<<endl<<endl;
        for (int i=0; i<N; i++) {
            cout<<i+1<<") "<<candidates[i].first<<endl;
        }
        cout<<"----------------------------------------------------------"<<endl;
    }

    void separation(const string& user1,const string& user2) {
        string u1 = lower(user1);
        string u2 = lower(user2);
        if (name_to_index.find(u1) == name_to_index.end()) return;
        if (name_to_index.find(u2) == name_to_index.end()) return;

        int id1 = name_to_index[u1];
        int id2 = name_to_index[u2];

        int separation = bfs(id1, id2);
        cout<<endl;
        cout<<"The distance between "<<u1<<"and "<<u2<<"is: ["<<separation<<"]"<<endl;
        cout<<"----------------------------------------------------------"<<endl;

    }

    void addPost(const string& user, string content) {
        string u = lower(user);
        if (name_to_index.find(u) == name_to_index.end()) return;

        int id = name_to_index[u];
        user_posts[id]->insert(content);
    }

    void outputPosts(const string& user, int N) {
        string u = lower(user);
        if (name_to_index.find(u) == name_to_index.end()) return;
        int id = name_to_index[u];
        cout<<endl;
        cout<<user<<" has made the following posts, sorted by latest:  "<<endl<<endl;
        user_posts[id]->output_posts(N);
        cout<<"----------------------------------------------------------"<<endl;
    }
};





int main() {
    Graph graph;
    string next;

    while (true) {
        cout<< "-> ";
        getline(cin, next);

        stringstream ss(next);
        string command;
        ss >> command;

        if (command == "EXIT") {
            cout<<"Exiting..."<<endl;
            break;
        }
        if (command == "ADD_USER") {
            string user;
            ss >> user;
            graph.addUser(user);
        }
        else if (command == "ADD_FRIEND") {
            string user1;
            ss >> user1;
            string user2;
            ss >> user2;
            graph.addFriend(user1, user2);
        }
        else if (command == "LIST_FRIENDS") {
            string user;
            ss >> user;
            graph.listFriends(user);
        }
        else if (command == "SUGGEST_FRIENDS") {
            string user;
            ss >> user;
            int N;
            ss >> N;
            graph.suggestFriends(user, N);
        }
        else if (command == "DEGREES_OF_SEPARATION") {
            string user1;
            ss >> user1;
            string user2;
            ss >> user2;
            graph.separation(user1, user2);
        }
        else if (command == "ADD_POST") {
            string user;
            ss >> user;
            string content;
            getline(ss, content);
            graph.addPost(user, content);
        }
        else if (command == "OUTPUT_POSTS") {
            string user;
            ss >> user;
            int N;
            ss >> N;
            graph.outputPosts(user, N);
        }
        else if (command == "HELP") {
            cout<<"You can use the following commands:"<<endl<<endl;
	    cout<<"HELP"<<endl<<endl;	
            cout<<"ADD_USER <username>"<<endl<<endl;
            cout<<"ADD_FRIEND <username1> <username2>"<<endl<<endl;
            cout<<"LIST_FRIENDS <username>"<<endl<<endl;
            cout<<"SUGGEST_FRIENDS <username> <int N>(no. of suggestions)"<<endl<<endl;
            cout<<"DEGREES_OF_SEPARATION <username1> <username2>"<<endl<<endl;
            cout<<"ADD_POST <username1> <content>"<<endl<<endl;
            cout<<"OUTPUT_POSTS <username1> <int N>"<<endl<<endl;
	    cout<<"EXIT"<<endl<<endl;
        }
        else {
            cout<<"Unrecognized command. Please try again."<<endl;
        }
    }

    return 0;
}
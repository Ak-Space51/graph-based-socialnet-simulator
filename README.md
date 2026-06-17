# SocialNet Simulator - Long Assignment 2
**By:** Aakarsh Antriksh  
**Course:** COL106- Data Structures & Algorithms

---

## Overview
This program simulates a simple social networking system where users can:
- Add friends
- view list of friends and get friendship suggestions.
- Post text content.
- Check degrees of separation between users.

The system uses:
- **Graph** data structure to store friendships
  - I use hashmaps from name to vertex index and vice-versa
  - hashmap to connect the index to the AVLtree of posts made by the user.
  - An integer vertex to store the indices and an adjacency list.
- **AVL Tree** to manage user posts efficiently (sorted by recency)
  

---

## Compilation
You can compile manually:

```bash
g++ -std=c++11 -Wall -Wextra -O2 -o LongAssignment_2 main.cpp
```
To run the shellscript, in the terminal, just run: 
```bash
./compile.sh
```
This has been tested with gitbash.
After the compilation is done, project can be run by running the following in the terminal:
```bash
./LongAssignment_2
```
---
The project should run after this. The following commands can be made:

| parameters |

- **ADD USER** : |username|  Adds a new user to the network, initially with no friends and no posts.
- **ADD FRIEND** : |username1| |username2| Establishes a bidirectional friendship between two existing
usernames.
- **LIST FRIENDS** : |username| Prints an alphabetically sorted list of the specified username’s friends.
- **SUGGEST FRIENDS** : |username| |int N| Recommends up to N new friends who are ”friends of a friend”
but not already friends.
  - • Ranking: Recommendations are ranked by the number of mutual friends (descending). Ties are
  broken by alphabetical order of usernames.
  - • Edge Cases: If N is 0, output nothing. If fewer than N candidates exist, lists all available.
- **DEGREES OF SEPARATION** : |username1| |username2| Calculates the length of the shortest path of
  friendships between two usernames. If no path exists, reports -1.

- **ADD POST** : |username| "|post content|" Add a post whose content is the post content string,
  to the posts created by the specified user.
- **OUTPUT POSTS** : |username| |int N| Output the most recent N posts of the user, in reverse chronological
  order. If N is -1, all the posts by the user are displayed. If there are fewer than N posts by the user,
  then lists all available posts.
- **HELP** : Displays all possible commands.
- **EXIT** : exits the program.
---
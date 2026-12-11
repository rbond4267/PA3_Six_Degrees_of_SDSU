1. The [] trap. indexOf uses count and at. Say someone changed it to return index_[name];. What would your program do 
when a user types a name that is not in the network? Be specific about what happens to index.

If the user typed a name that is not in the network, the call to index_[name] would unintentionally add a key to 
index_, and it would be set to 0.

2. Two shortest paths. Kai and Nia have two different shortest paths in the sample network.
Which one does your program print? Explain why, using what you know about addEdge and
BFS.

My program prints the path as Kai -> Luz -> Milo -> Nia. This is because add edge adds a friendship connection at the 
start of the chain as an adjacency list, which BFS then uses it to encounter new neighbors in that order. BFS then 
processes Luz’s adjacency list and discovers Milo before the alternative route through Jade. In this way, paths with the 
same shortest distance can sometimes be reached in different ways using BFS.

3. BFS or DFS. Why does degrees of separation use BFS and not DFS? Describe a network
where DFS would print a longer path.

Degrees of separation uses BFS to find the shortest path between two vertices. DFS recursively visits neighboring vertices 
using the call stack, which follows LIFO order, while BFS uses a FIFO queue. Because DFS explores one branch deeply 
before backtracking, the order of the neighbors matters. If two vertices are connected by paths of different lengths, 
DFS may follow the longer path first because it does not know which neighbor leads to the shortest path.

For example consider this simple graph with starting point Alex end point Dominic: 
Alex-Dominic Alex-Brett Brett-Carrie Carrie-Dominic

If we do DFS alphabetical, it will go Alex->Brett->Carrie->Dominic, however, BFS is Alex->Dominic.
DFS which has two more edges than BFS in this case.

4. Big O. With V people and E friendships, what is the Big O of one call to degreesOfSeparation?
Your load looks up two names in index for every FRIENDS line. With P people and F friend-
ships, what is the Big O of load on average? What would it be if every name landed in the
same bucket?


The big O of degreeOfSeparation is O(V + E) because every vertex (person) and edge (E) is visited once. The big O of
load on average is O(P + F) since unordered map lookups are only O(1) on average. If every name were loaded into the same bucket,
it could jump to O(P² + PF) since each lookup needs O(P).


5. Double pointers. adj is a Node<int>**. In PA2, choices was a Scene<T>**. What is the same about them, and what is
   different? Why is adj sized to capacity and not to the number of friendships?

The first difference is that they are both different types, Scene is generic and Node is type int.  Node<int>** is meant
to point to the head of a chain of neighbors and Scene<T>** stores pointers to scene objects. adj[] needs to be set to
capacity and not the number of current vertices because each vertex needs its own adjacency list. The number of friendships
affected the linked-list nodes, not the overall array.

6. Your network. Describe your network in two or three sentences. Run all three questions
   on it. What did the program tell you that you did not expect?

My network txt file consists of various eccentric characters, many of whom represent humorous contrasts. I ran all three
questions on my network and found that Max and Kieran have two possible two-step connections, and Kieran is suggested
to Max because they share Jasmine and Wilma as mutual friends. The friend-groups question showed three groups. Though I
tried to make each group split into friendships with similar people. I was surprised that the characters separated into 
disconnected groups based entirely on the friendships I entered, rather than on their personalities.
#include <stdio.h>
#include <stdlib.h>

#define MAX 500 // Maximum size of our stack


// ----------------- STRUCTS AND HELPER FUNCTIONS -----------------

// 		--------------- STACK -------------------
typedef struct {
	int data[MAX];
	int top;
} Stack;

// initialize stack
void init(Stack *s){
	s->top = -1;
}

// Check stack empty
int isEmpty(Stack *s){
	return s->top == -1;
}

// check if full
int isFull(Stack *s){
	return s->top== MAX -1;
}

// Push elem in stack
void push(Stack *s, int val){
	if(isFull(s)){
			printf("STACK FULL!!\n");
			return;
	}		
	s->data[++s->top] = val;
}

int pop(Stack *s){
		if( isEmpty(s) ){
			printf("STACK EMPTY!!\n");
			return -1;
		}
		return s->data[s->top--];
}

// 		-----------------------------------------

//    ----------- CYCLE DETECTION -------------

// INITIALIZE FIRST AND LAST NODE OF CYCLE WE'RE ABOUT TO FIND
int cycleBegin = -1, cycleEnd = -1;


// FUNCTION TO RUN DFS ON GRAPH AND FIND CYCLE BEFORE ATTEMPTING TO FIND TOPOLOGICAL ORDERING
// IF CYCLE IS FOUND, GRAPH is NOT A DIRECTED ACYCLIC GRAPH ( DAG ) SO WE
// CAN'T HAVE TOPOLOGICAL SORT OF GRAPH.
int dfsCycle(int n, int adj[n][n], int node, int visited[], int parent[]){
	// SET CURRENT NODE TO VISITED TRUE
	visited[node] = 1; // visit the node
	
	// FOR EACH ELEMENT THAT CAN BE A NEIGHBOUR OF NODE
	// IF IT IS A NEIGHBOUR
	// AND IS UNVISITED
	// SET PARENT TO NODE
	// AND CHECK IF IT MAKES A CYCLE RECURSIVELY
	// OTHERWISE IF IT IS VISITED BEFORE, WE HAVE FOUND A BACK EDGE SO A CYCLE EXISTS
	for (int j =0; j<n; j++){
		if(adj[node][j]) {
				if (visited[j] == 0){
						parent[j] = node;
						if(dfsCycle(n, adj, j, visited, parent)) return 1;
				} else if (visited[j] == 1){
						// A BACK EDGE HAS BEEN FOUND HERE !!
						cycleBegin = j;
						cycleEnd = node;
						return 1;
				}
			}
		}
	visited[node] = 2; // FINISHED
	return 0;

	}


// THIS FUNCTION TELLS US IF THE GRAPH HAS A CYCLE GIVEN NUMBER OF ELEMENTS IN GRAPH 
// AND ADJECANCY MATRIX OF GRAPH
int hasCycle(int n, int adj[n][n]) {
	int visited[n], parent[n];
	// INITIALIZE parent and visited arryas !!
	for (int i = 0; i< n; i++){
		visited[i] = 0; // SET VISITED NO FALSE
		parent[i] = -1; // SET NO PARENT FOR ALL NODES
	}


	// FOR ALL NODES THAT ARE NOT VISITED IN GRAPH, RUNS DFSCYCLE
	// IF CYCLE EXISTS, GET AND PRINT CYCLE
	for (int i =0; i<n; i++){
		if (visited[i] == 0){
			if(dfsCycle(n, adj, i, visited, parent)) {
				// HERE WE SHOW THE CYCLE IF IT EXISTS! !
				int cycle[MAX], len = 0;
				cycle[len++] = cycleBegin;
				for (int v = cycleEnd; v!=cycleBegin; v = parent[v]){
					cycle[len++] = v;
				}
				cycle[len++] = cycleBegin;

				printf("CYCLE FOUND ! :\n");
				for (int k = len -1; k >= 0; k--){
					if( k != 0){ printf("%d -> ", cycle[k]);}
					else { printf("%d", cycle[k]);}
				}
				printf("\n");
				return 1;
			}
		}
	}
	return 0;
}
//    -----------------------------------------

//	  -----------TOPOLOGICAL ORDERING BY DFS CODE ------------
	// THIS FUNCTION IS DFS SPECIALIZED FOR THE TOPOLOGICAL SORT FUNCTION BELOW IN THIS SECTION 
	// THERE IS ANOTHER DFS FUNCTION THAT IS MORE SIMPLE IN CYCLE DETECTION SECTION, TO FIND CYCLES !!
		void dfsTopo(int n, int adj[n][n], int node, int visited[], Stack *s) {
		// IN THE BEGINNING SET CURRENT NODE TO VISITED = TRUE 
		visited[node] = 1;

		for (int j = 0; j < n; j++){
			// CHECK IF NEIGHBOUR AVAILABLE AND RUN RECURSIVELY
			// EXPLORE NEIGHBOURS HERE
				if (adj[node][j] == 1 && !visited[j]){
					  // RUN DFSTOPO ON NEIGHBOUR
						dfsTopo(n, adj, j, visited, s);
				}
	
		}
		
		// POST ORDER ! 
		// PUSH NODES INTO DFSTOPO STACK IN A POST ORDER FASION !!
		push(s, node);

		}



// THIS FUNCTION GOES THROUGH THE DAG AND USES DFS ON EACH UNVISITED NODE TO FIND 
// NEIGHBOURS THAT HAVE A PATH FROM NODE TO THEM
// AND PUSHES THE NODES INTO THE STACK IN ORDER TO FIND THE TOPOLOGICAL ORDERING
void getTopologicalOrder(int n,int adj[n][n]){
	  // DEFINE VISITED ARRAY
		int visited[n];
		
		// INITIAL SETTING 
		for (int i = 0; i < n; i++) visited[i] = 0; // SET ALL INITIAL VISITED = 0 FOR ALL NODES IN GRAPH

		// Stack to keep the topologiacl sort as we go
		Stack s;
		// INITIALIZE STACK, SET top = -1
		init(&s);
    
		// FOR EACH NODE IN GRAPH THAT IS NOT VISITED, RUN DFSTOPO AND PUSH ACCORDINGLY TO STACK INITIALIZED ABOVE.
		for (int i =0; i< n; i++){
			if(!visited[i]){
					dfsTopo(n, adj, i, visited, &s); // RUN DSF on NODE i
			}
		}
		
		// PRINT THE TOPOLOGICAL ORDER OF DAG.
		printf("------\tTOPOLOGICAL ORDER : \n");
		while(!isEmpty(&s)) {
				printf("%d ", pop(&s));
		}
		printf("\n");
}

// 		-----------------------------------------

//	  ----------- HELPER FUNCTIONS ------------


// READ GRAPH FROM ADJACENCY MATRIX GIVEN
// n number of vertices
// adj[][] MATRIX OF ADJACECY
// fp FILE IN C 
void getAdjMat(int n, int adj[n][n],FILE *fp){
	for (int i=0; i <n; i++){
		for (int j=0; j <n; j++){
				fscanf(fp, "%d", &adj[i][j]);
		}
	}
	
}

// 		-----------------------------------------

// -----------------------------------------------------------------

int main(){

	// get input graph.txt
	FILE *inputfile = fopen("graph.txt", "r");
	if (inputfile == NULL) {
			perror("ERROR : COULDN'T OPEN graph.txt !!! ");
			return 1;
	}

	// GET n FROM FIRST LINE OF graph.txt
	int n; 
	fscanf(inputfile, "%d", &n);

	// GET ADJACENCY MATRIX FROM LINE 2 to n+1 OF graph.txt
	int graph[n][n];
	getAdjMat(n, graph, inputfile);
	fclose(inputfile);


	// IF CYCLE EXISTS , THEN PRINTF CYCLE
	if (hasCycle(n, graph)){
		printf("CYCLE EXISTS, graph.txt is not DAG (DIRECTED ACYCLIC GRAPH) ! \n\t NO TOPOLOGICAL ORDERING POSSIBLE!!\n");
	}else {
		// IF NO CYCLE THEN graph.txt IS A DAG, PRINT TOPOLOGICAL ORDERIGN OF DAG !!
		getTopologicalOrder(n, graph);
	}

	return 0; // FINISH PROGRAM ! !! ! !
}

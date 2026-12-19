// Hit the target

// 1. Define structure for queue elements

typedef struct
{
    int r;
    int c;
    int dist;
} Node;

// 2. Structure for queue implementation

Node q[200];
int q_front = 0;
int q_rear = 0;

void push(Node x)
{
    q[(q_rear++)] = x;
}

void pop() { q_front++; }

Node front() { return q[q_front]; }

int size() { return q_rear - q_front; }

// 3. Main logic: BFS

int main()
{
    int m, n;
    scanf("%d %d", &m, &n);

    // input grid + corresponding visited grid
    int grid[15][15];
    int visited[15][15] = {0};

    // Input grid
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &grid[i][j]);
        }
    }

    // Direction arrays (up, down, left, right)
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    // Initialize bfs to top left corner
    Node start = {0, 0, 1};
    // starting dist is 1 cuzstart point is also included in point covered
    push(start);
    visited[0][0] = 1;

    // the loop:
    while (size() > 0)
    {
        Node curr = front();
        pop();

        // If we hit our target '2':
        if (grid[curr.r][curr.c] == 2)
        {
            printf("%d", curr.dist);
            return 0;
        }

        // loop through all 4 directions
        for (int i = 0; i < 4; i++)
        {
            int nr = curr.r + dr[i];
            int nc = curr.c + dc[i];

            // condn 1: check boundaries
            if (nr >= 0 && nr < m && nc >= 0 && nc < n)
            {
                // check if it's not blocked by 1 and not visited:
                if (visited[nr][nc] = 0 && grid[nr][nc] != 1)
                {
                    visited[nr][nc] = 1;
                    Node next = {nr, nc, curr.dist + 1};
                    push(next);
                }
            }
        }
    }

    return 0;
}
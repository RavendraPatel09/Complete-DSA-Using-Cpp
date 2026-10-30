import heapq

class Solution:
    def shortestPath(self, n, edges, labels, k):

        graph = [[] for _ in range(n)]

        for u, v, w in edges:
            graph[u].append((v, w))

        pq = [(0, 0, 1)]

        dist = {}

        while pq:
            cost, node, count = heapq.heappop(pq)

            if node == n - 1:
                return cost

            # Explore neighbours
            for nei, weight in graph[node]:

                if labels[nei] == labels[node]:
                    new_count = count + 1
                else:
                    new_count = 1

                if new_count > k:
                    continue

                state = (nei, new_count)

                new_cost = cost + weight

                if new_cost < dist.get(state, float('inf')):
                    dist[state] = new_cost
                    heapq.heappush(
                        pq, (new_cost, nei, new_count)
                    )

        return -1
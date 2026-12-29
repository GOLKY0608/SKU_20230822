import csv
import matplotlib.pyplot as plt
import matplotlib.font_manager as fm

plt.rcParams['font.family'] = 'DejaVu Sans' #한글 폰트 설정

#===== MST 그래프 (Kruskal & Prim) =====
mst_n = []
kruskal_time = []
prim_time = []

with open('MST_result.csv', 'r') as f:
    reader = csv.DictReader(f)
    for row in reader:
        mst_n.append(int(row['nVtx']))
        kruskal_time.append(float(row['Kruskal']))
        prim_time.append(float(row['Prim']))

plt.figure(figsize=(8, 5))
plt.plot(mst_n, kruskal_time, marker='o', label='MST Kruskal')
plt.plot(mst_n, prim_time, marker='s', label='MST Prim')
plt.xlabel('Number of Vertices')
plt.ylabel('Time (seconds)')
plt.title('Minimum Spanning Tree (Kruskal & Prim)')
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig('MST_graph.png', dpi=150)
plt.close()
print("MST_graph.png 저장 완료")

#===== 최단경로 그래프 (Dijkstra & Floyd) =====
sp_n = []
dijkstra_time = []
floyd_time = []

with open('ShortestPath_result.csv', 'r') as f:
    reader = csv.DictReader(f)
    for row in reader:
        sp_n.append(int(row['nVtx']))
        dijkstra_time.append(float(row['Dijkstra']))
        floyd_time.append(float(row['Floyd']))

plt.figure(figsize=(8, 5))
plt.plot(sp_n, dijkstra_time, marker='o', label='Dijkstra')
plt.plot(sp_n, floyd_time, marker='s', label='Floyd')
plt.xlabel('Number of Vertices')
plt.ylabel('Time (seconds)')
plt.title('Shortest Path (Dijkstra & Floyd)')
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig('ShortestPath_graph.png', dpi=150)
plt.close()
print("ShortestPath_graph.png 저장 완료")

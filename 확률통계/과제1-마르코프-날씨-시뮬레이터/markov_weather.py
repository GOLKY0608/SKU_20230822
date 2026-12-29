import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
from matplotlib import font_manager

for font in ["Malgun Gothic", "AppleGothic", "NanumGothic", "Noto Sans CJK KR", "Noto Sans CJK JP"]:
    if font in {f.name for f in font_manager.fontManager.ttflist}:
        plt.rcParams["font.family"] = font
        break
plt.rcParams["axes.unicode_minus"] = False

states = ["맑음", "흐림", "비", "눈"]
states_en = ["Sunny", "Cloudy", "Rainy", "Snowy"]

Q = np.array([[0.55, 0.20, 0.15, 0.10],
              [0.30, 0.40, 0.20, 0.10],
              [0.20, 0.35, 0.35, 0.10],
              [0.15, 0.30, 0.15, 0.40]])


def validate_transition_matrix(P):
    assert P.ndim == 2 and P.shape[0] == P.shape[1], "정방행렬이 아닙니다."
    assert np.all((P >= 0) & (P <= 1)), "0~1 범위를 벗어난 확률이 있습니다."
    row_sums = P.sum(axis=1)
    assert np.allclose(row_sums, 1.0), f"행의 합이 1이 아닙니다: {row_sums}"
    print("[검증 완료] 각 행의 합:", row_sums)
    return True


validate_transition_matrix(Q)

num_days = 30
initial_state = np.array([1.0, 0.0, 0.0, 0.0])

state_vector = initial_state.copy()
prob_history = [state_vector.copy()]
for _ in range(num_days):
    state_vector = np.dot(state_vector, Q)
    prob_history.append(state_vector.copy())
prob_history = np.array(prob_history)

np.random.seed(42)
current_state = "맑음"
weather_history = [current_state]
for _ in range(num_days):
    idx = states.index(current_state)
    current_state = np.random.choice(states, p=Q[idx])
    weather_history.append(str(current_state))

steady_iter = prob_history[-1]

eigvals, eigvecs = np.linalg.eig(Q.T)
steady_eig = np.real(eigvecs[:, np.argmin(np.abs(eigvals - 1))])
steady_eig = steady_eig / steady_eig.sum()

diffs = np.abs(np.diff(prob_history, axis=0)).max(axis=1)
converge_day = int(np.argmax(diffs < 1e-3)) + 1

print("\n[30일차 상태 확률]")
for s, p in zip(states, steady_iter):
    print(f"  {s}: {p:.4f}")
print("\n[고유벡터로 구한 이론적 정상 상태]")
for s, p in zip(states, steady_eig):
    print(f"  {s}: {p:.4f}")
print(f"\n약 {converge_day}일차부터 확률 변화가 0.001 미만으로 안정됨")
print("샘플링된 날씨 이력:", weather_history)

df = pd.DataFrame(prob_history.round(6), columns=[f"P({s})" for s in states])
df.insert(0, "Day", range(num_days + 1))
df["샘플링 날씨"] = weather_history
df.to_csv("markov_weather_result.csv", index=False, encoding="utf-8-sig")
print("\n결과표 저장: markov_weather_result.csv")

colors = ["#F2A900", "#7F8C8D", "#2E86DE", "#8E44AD"]
days = np.arange(num_days + 1)

plt.figure(figsize=(9, 5.5))
for i in range(len(states)):
    plt.plot(days, prob_history[:, i], marker="o", markersize=3,
             color=colors[i], label=f"{states[i]} ({states_en[i]})")
    plt.axhline(steady_eig[i], color=colors[i], linestyle="--",
                linewidth=0.8, alpha=0.6)
plt.xlabel("반복 횟수 (Days)")
plt.ylabel("상태 확률")
plt.title("마르코프 날씨 모델: 상태별 확률 변화와 정상 상태 수렴")
plt.xlim(0, num_days)
plt.ylim(0, 1.05)
plt.grid(alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig("state_probability_evolution.png", dpi=150)
plt.show()

plt.figure(figsize=(9, 2.8))
plt.plot(days, [states.index(w) for w in weather_history],
         drawstyle="steps-post", color="#2E86DE")
plt.yticks(range(len(states)), states)
plt.xlabel("Day")
plt.title("np.random.choice로 샘플링한 30일간의 날씨 이력")
plt.grid(alpha=0.3)
plt.tight_layout()
plt.savefig("weather_history.png", dpi=150)
plt.show()

best = int(np.argmax(steady_eig))
print(f"""
[결과 해석]
초기 상태를 '맑음'(1, 0, 0, 0)으로 두고 전이 행렬 Q를 반복해서 곱한 결과,
약 {converge_day}일 이후로는 확률이 거의 변하지 않는 정상 상태에 도달했다.
정상 상태 확률은 맑음 {steady_eig[0]:.1%}, 흐림 {steady_eig[1]:.1%},
비 {steady_eig[2]:.1%}, 눈 {steady_eig[3]:.1%} 이며,
최종적으로 '{states[best]}'의 확률이 가장 높게 수렴한다.
이 값은 초기 상태와 무관하게 전이 행렬 Q만으로 결정된다(마르코프 성질).
""")

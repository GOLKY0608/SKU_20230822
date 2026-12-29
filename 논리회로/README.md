# 논리회로

| 학기 | 프로젝트 | 구분 | 자료 |
| --- | --- | --- | --- |
| 2학년 2학기 | [8비트 병렬 가감산기](#8비트-병렬-가감산기) | 개인 | [발표자료](8비트-병렬-가감산기/발표자료.pdf), [CircuitVerse 파일](8비트-병렬-가감산기/8비트_병렬_가감산기.cv) |

---

## 8비트 병렬 가감산기

8비트 덧셈과 뺄셈을 회로 하나로 처리하는 가감산기를 CircuitVerse와 Tinkercad로 각각 설계하고, 두 시뮬레이션의 결과를 비교했습니다.

| CircuitVerse | Tinkercad |
| :---: | :---: |
| <img src="8비트-병렬-가감산기/images/05_CircuitVerse_결과.jpg" alt="CircuitVerse 시뮬레이션 결과" width="420"> | <img src="8비트-병렬-가감산기/images/06_Tinkercad_결과.jpg" alt="Tinkercad 시뮬레이션 결과" width="420"> |

### 1. 동작 원리

<img src="8비트-병렬-가감산기/images/01_동작원리.jpg" alt="덧셈기 하나로 뺄셈까지 하는 원리" width="640">

뺄셈은 `A - B = A + (B를 뒤집은 값) + 1`로 바꿔 계산합니다. SUB가 1이면 XOR 게이트 8개가 B를 뒤집고, 가산기의 첫 자리올림 입력에 1이 더해집니다.

### 2. 설계

| CircuitVerse: 작은 회로를 쌓은 구조 | Tinkercad: 실제 IC로 배치 |
| :---: | :---: |
| <img src="8비트-병렬-가감산기/images/02_CircuitVerse_설계.jpg" alt="CircuitVerse 계층 설계" width="420"> | <img src="8비트-병렬-가감산기/images/03_Tinkercad_배치.jpg" alt="Tinkercad 부품 배치" width="420"> |

- CircuitVerse에서는 전가산기(FA)를 한 번 만들어 4비트 가산기(ADD4)에 쓰고, 이를 다시 8비트 회로(Main)에 재사용했습니다.
- Tinkercad에서는 74HC86 3개와 74HC283 2개를 써서 브레드보드에 구성했습니다. 결과를 LED로 바로 표시해 IC를 7개에서 5개로 줄였습니다.

### 3. 검증

<img src="8비트-병렬-가감산기/images/07_검증.jpg" alt="덧셈, 뺄셈, 자리올림, 자리내림 검증 결과" width="640">

CircuitVerse에서 65가지, Tinkercad에서 24가지 입력을 넣어 보았고 모두 기대한 값과 일치했습니다.

`.cv` 파일은 [CircuitVerse](https://circuitverse.org/simulator)의 프로젝트 파일입니다.

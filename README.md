# DataPersistence-KimDaejin-03086508

반도체 시료 생산주문관리 시스템의 **PoC 2: 데이터 영속성 처리**.

`Sample`(시료) 엔티티에 대해 JSON 파일 기반의 영속성과 CRUD를 검증합니다.
외부 라이브러리 없이 최소한의 JSON 파서/직렬화기를 직접 구현했습니다.

## 구조

```
include/json/JsonValue.h        # 의존성 없는 최소 JSON 값 타입 (파싱/직렬화)
include/model/Sample.h          # Sample 엔티티 + JSON 변환
include/repository/SampleRepository.h  # 파일 기반 CRUD 저장소
src/                            # 위 헤더의 구현 + main.cpp (CRUD 데모)
data/samples.json               # 실행 시 생성/갱신되는 데이터 파일 (git 추적 제외)
```

## 영속성 동작 방식

- `SampleRepository`는 생성 시 `data/samples.json`을 읽어 메모리에 적재합니다.
- create/update/remove 등 변경 연산 직후 전체 목록을 JSON으로 다시 파일에 씁니다.
- 프로그램을 종료했다가 다시 실행해도 이전에 저장한 데이터가 그대로 조회됩니다
  (재실행 후 `[2] 전체 조회`로 확인 가능).

## 빌드 및 실행

```powershell
./build.ps1
./build/data_persistence.exe
```

## 검증 방법

1. `[1] 생성`으로 시료 1건 등록
2. 프로그램 종료 (`[0]`)
3. 다시 실행 후 `[2] 전체 조회` → 방금 등록한 시료가 남아있는지 확인 (영속성 검증)
4. `[4] 수정`, `[5] 삭제`로 나머지 CRUD 동작 확인

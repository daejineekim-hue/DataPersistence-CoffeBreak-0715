# CLAUDE.md

이 저장소는 반도체 시료 생산주문관리 시스템 개인과제의 **PoC 2 (데이터 영속성)** 입니다.

## 범위

- `Sample` 엔티티의 JSON 파일 영속성과 CRUD 검증만이 목적입니다.
- 주문/생산/모니터링 등 다른 도메인 기능은 다루지 않습니다.
- JSON 파싱/직렬화는 `include/json/JsonValue.*`에 자체 구현되어 있으며, 다른
  PoC(DataMonitor, DummyDataGenerator) 및 본 프로젝트에서도 동일한 방식을 재사용합니다.

## 규칙

- 모든 변경 연산(create/update/remove)은 즉시 파일에 저장합니다 (지연 저장/캐시 없음).
- `data/samples.json`은 실행 중 생성되는 데이터이므로 git에 커밋하지 않습니다 (`.gitignore` 참고).
- 빌드는 CMake 없이 `g++`로 직접 컴파일합니다 (`build.ps1` 참고).

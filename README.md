# DummyDataGenerator

반도체 시료 생산주문관리 시스템(SampleOrderSystem) 개발에 앞서, **Test용 Dummy Data를 생성하여 연결된 DB에 추가하는 PoC(Proof of Concept) 도구**입니다.

## 개요

- "S-Semi"의 반도체 시료 생산주문관리 시스템에서 사용하는 두 가지 핵심 데이터(**시료 Sample**, **주문 Order**)의 Dummy 데이터를 무작위로 생성합니다.
- 생성된 Dummy 데이터는 즉시 **연결된 DB에 추가(INSERT)** 되며, 프로그램을 재실행해도 이전에 추가된 데이터는 유지됩니다(데이터 영속성).
- 이번 PoC에서 "DB"는 `data/samples.csv`, `data/orders.csv` 두 개의 테이블 파일로 구성된 파일 기반 저장소이며, `Database` 클래스가 연결/테이블 생성을 담당합니다. 추후 SQLite 등 실제 DBMS로 교체하더라도 Repository 계층만 교체하면 되도록 설계했습니다.

## 실행 환경

- Windows, Visual Studio 2022 (v143 toolset)
- C++17
- 콘솔(Console) 애플리케이션

## 빌드 및 실행

1. `DummyDataGenerator-donggeon-0119.sln`을 Visual Studio로 열고 빌드합니다. (Debug/Release, x64/Win32 모두 지원)
2. 빌드된 실행 파일을 실행하면 실행 파일 위치를 기준으로 `data/` 디렉터리가 생성되고, 이곳에 CSV 형식의 테이블이 저장됩니다.

MSBuild로 커맨드라인 빌드 시:

```powershell
msbuild DummyDataGenerator-donggeon-0119.sln /p:Configuration=Debug /p:Platform=x64
```

## 메뉴 구성

```
==============================================
 반도체 시료 Dummy 데이터 생성 Tool
==============================================
 [1] 시료(Sample) Dummy 데이터 생성
 [2] 주문(Order) Dummy 데이터 생성
 [3] 시료 + 주문 일괄 생성
 [4] 현재 DB 데이터 현황 확인
 [0] 종료
----------------------------------------------
 선택 >
```

| 메뉴 | 설명 |
| --- | --- |
| 시료 Dummy 데이터 생성 | 입력한 개수만큼 시료(ID, 이름, 평균생산시간, 수율, 재고)를 무작위로 생성하여 `samples` 테이블에 추가 |
| 주문 Dummy 데이터 생성 | 입력한 개수만큼 주문(주문번호, 시료ID, 고객명, 수량, 상태, 주문일시)을 무작위로 생성하여 `orders` 테이블에 추가. 이때 시료ID는 DB에 이미 등록된 시료 중에서 무작위로 참조하므로, 먼저 시료를 1건 이상 생성해야 합니다. |
| 시료 + 주문 일괄 생성 | 시료와 주문을 한 번에 원하는 개수만큼 생성 |
| 현재 DB 데이터 현황 확인 | 현재 DB에 저장된 시료 수 / 주문 수를 확인 |

## 생성 데이터 규칙

### 시료(Sample)

| 속성 | 규칙 |
| --- | --- |
| 시료 ID | `S-001`부터 순번으로 자동 발급 |
| 이름 | 반도체 시료 이름 후보군(실리콘 웨이퍼, GaN 에피택셜, SiC 파워기판 등)에서 무작위 선택 |
| 평균 생산시간 | 0.1 ~ 1.0 (min/ea) 사이 무작위 실수 |
| 수율 | 0.75 ~ 0.99 사이 무작위 실수 |
| 재고 | 0 ~ 1000 사이 무작위 정수 |

### 주문(Order)

| 속성 | 규칙 |
| --- | --- |
| 주문번호 | `ORD-YYYYMMDD-0001` 형식으로, 당일 발급 순번에 따라 자동 채번 |
| 시료 ID | DB에 등록된 시료 중 무작위 선택 |
| 고객명 | 고객사/연구기관 후보군에서 무작위 선택 |
| 주문 수량 | 10 ~ 500 사이 무작위 정수 |
| 상태 | `RESERVED`, `REJECTED`, `PRODUCING`, `CONFIRMED`, `RELEASED` 중 무작위 선택 |
| 주문일시 | 생성 시점의 로컬 시각 |

## 프로젝트 구조 (MVC 기반 계층 분리)

```
DummyDataGenerator-donggeon-0119/
├── Model/            # Sample, Order, OrderStatus 등 도메인 모델
├── Repository/        # Database(연결), CsvUtil, SampleRepository, OrderRepository (DB 접근 계층)
├── Generator/          # DummyDataGenerator (Dummy 데이터 생성 로직)
├── View/               # ConsoleView (콘솔 입출력)
├── Controller/         # AppController (메뉴 흐름 제어 및 계층 간 조율)
└── main.cpp
```

- **Model**: 시료/주문 데이터를 표현하는 순수 데이터 구조체
- **Repository**: "연결된 DB"에 대한 CRUD를 담당. `Database`가 연결 및 테이블 파일 생성을 책임지고, `SampleRepository`/`OrderRepository`가 각 테이블에 대한 Insert/조회/ID 채번을 담당
- **Generator**: ID를 제외한 나머지 속성값을 무작위로 채워 Dummy 데이터의 "내용"을 생성
- **View**: 메뉴 출력, 입력 수신, 생성 결과 및 DB 현황 출력만 담당하며 비즈니스 로직을 갖지 않음
- **Controller**: 사용자 입력에 따라 Generator로 데이터를 만들고, Repository를 통해 DB에 반영한 뒤 View로 결과를 전달

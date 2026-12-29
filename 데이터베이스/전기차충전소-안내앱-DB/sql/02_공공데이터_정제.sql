-- ① 스테이징 테이블 생성
-- stg_api: API 응답을 그대로 받는 테이블
-- stg_pick: 선정한 300곳의 충전소ID를 담는 테이블
CREATE TABLE stg_api (
    statNm VARCHAR(45),
    statId VARCHAR(45),
    chgerId VARCHAR(45),
    chgerType VARCHAR(45),
    addr VARCHAR(100),
    useTime VARCHAR(45),
    busiId VARCHAR(45),
    busiNm VARCHAR(45),
    busiCall VARCHAR(45),
    stat VARCHAR(45),
    output VARCHAR(45),
    zcode VARCHAR(45),
    zscode VARCHAR(45),
    parkingFree VARCHAR(45),
    limitYn VARCHAR(45),
    delYn VARCHAR(45)
);

CREATE TABLE stg_pick (
    statId VARCHAR(45),
    zscode VARCHAR(45),
    충전기수 INT,
    급속보유 INT
);

-- ② 충전소 선정 쿼리
-- 안양시(41170) 쿼리. 군포시(41410)와 의왕시(41430)도 zscode만 바꾼 같은 쿼리를 실행하여 UNION ALL로 합쳤다.
select statId, max(zscode) as zscode, count(*) as 충전기수,
       max(if(chgerType in ('01','03','04','05','06','07'), 1, 0)) as 급속보유
from stg_api
where zscode = '41170' and delYn = 'N'
  and statId not in (select statId from stg_api where chgerType = '11')
group by statId
having count(*) <= 10 and count(distinct limitYn) = 1
order by rand(2026) limit 100;

-- ③ 코드 변환표
create table stg_stat (code varchar(5), 상태명 varchar(45));
insert into stg_stat values ('0','알수없음'),('1','통신이상'),('2','충전대기'),('3','충전중'),
    ('4','운영중지'),('5','점검중'),('6','예약중'),('9','상태미확인');

create table stg_type (code varchar(5), 방식 varchar(45));
insert into stg_type values ('01','DC차데모'),('02','AC완속'),('03','DC차데모'),('03','AC3상'),
    ('04','DC콤보'),('05','DC차데모'),('05','DC콤보'),('06','DC차데모'),('06','AC3상'),
    ('06','DC콤보'),('07','AC3상'),('08','DC콤보(완속)');

-- ④ 테이블별 SELECT문

-- 충전소 (300건)
select distinct a.statId as 충전소ID, a.zscode as 지역코드, a.busiId as 기관ID,
       a.statNm as 충전소명, a.addr as 상세주소
from stg_api a join stg_pick p on a.statId = p.statId;

-- 충전기 (1,015건)
select a.statId as 충전소ID, a.chgerId as 충전기ID,
       if(a.chgerType in ('01','03','04','05','06','07'), '급속', '완속') as 급속여부,
       s.상태명 as 현재상태
from stg_api a join stg_pick p on a.statId = p.statId
               join stg_stat s on a.stat = s.code;

-- 운영정책 (300건)
select distinct a.statId as 충전소ID, 1 as 정책번호,
       if(ltrim(rtrim(a.useTime)) = '', null, ltrim(rtrim(a.useTime))) as 운영시간,
       if(a.parkingFree = 'Y', 'N', if(a.parkingFree = 'N', 'Y', null)) as 주차료부과여부,
       a.limitYn as 이용자제한여부
from stg_api a join stg_pick p on a.statId = p.statId;

-- 충전기 충전방식 (1,045건)
select a.chgerId as 충전기ID, a.statId as 충전소ID, t.방식 as 충전방식
from stg_api a join stg_pick p on a.statId = p.statId
               join stg_type t on a.chgerType = t.code;

-- 운영기관 연락처 (66건)
select distinct busiId as 기관ID,
       replace(replace(ltrim(rtrim(busiCall)), '-', ''), ')', '') as 연락처
from stg_api
where substring(ltrim(busiCall), 1, 1) in ('0', '1');

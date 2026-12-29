/*지역*/
CREATE TABLE 지역(
    지역코드 INT,
    지역명 VARCHAR(45) NOT NULL,
    PRIMARY KEY (지역코드)
);

/*운영기관*/
CREATE TABLE 운영기관(
    기관ID VARCHAR(45),
    기관명 VARCHAR(45) NOT NULL,
    PRIMARY KEY (기관ID)
);

/*운영기관 연락처*/
CREATE TABLE `운영기관 연락처`(
    기관ID VARCHAR(45),
    연락처 VARCHAR(45) NOT NULL,
    PRIMARY KEY (기관ID, 연락처),
    FOREIGN KEY (기관ID) REFERENCES 운영기관(기관ID)
);

/*충전소*/
CREATE TABLE 충전소(
    충전소ID VARCHAR(45),
    지역코드 INT NOT NULL,
    기관ID VARCHAR(45) NOT NULL,
    충전소명 VARCHAR(45) NOT NULL,
    상세주소 VARCHAR(100),
    PRIMARY KEY (충전소ID),
    FOREIGN KEY (지역코드) REFERENCES 지역(지역코드),
    FOREIGN KEY (기관ID) REFERENCES 운영기관(기관ID)
);

/*충전기*/
CREATE TABLE 충전기(
    충전소ID VARCHAR(45),
    충전기ID INT,
    급속여부 VARCHAR(45),
    현재상태 VARCHAR(45),
    PRIMARY KEY (충전소ID, 충전기ID),
    FOREIGN KEY (충전소ID) REFERENCES 충전소(충전소ID)
);

/*충전기 충전방식*/
CREATE TABLE `충전기 충전방식`(
    충전기ID INT,
    충전소ID VARCHAR(45),
    충전방식 VARCHAR(45) NOT NULL,
    PRIMARY KEY (충전기ID, 충전소ID, 충전방식),
    FOREIGN KEY (충전소ID, 충전기ID) REFERENCES 충전기(충전소ID, 충전기ID)
);

/*운영정책*/
CREATE TABLE 운영정책(
    충전소ID VARCHAR(45),
    정책번호 INT,
    운영시간 VARCHAR(45),
    주차료부과여부 VARCHAR(45),
    이용자제한여부 VARCHAR(45),
    PRIMARY KEY (충전소ID, 정책번호),
    FOREIGN KEY (충전소ID) REFERENCES 충전소(충전소ID)
);

/*사용자*/
CREATE TABLE 사용자(
    사용자ID INT,
    닉네임 VARCHAR(45) NOT NULL,
    차종 VARCHAR(45),
    PRIMARY KEY (사용자ID)
);

/*사용내역*/
CREATE TABLE 사용내역(
    사용자ID INT,
    충전소ID VARCHAR(45),
    충전번호 INT,
    충전비용 INT NOT NULL,
    충전량 DECIMAL(10, 2) NOT NULL,
    PRIMARY KEY (사용자ID, 충전소ID, 충전번호),
    FOREIGN KEY (사용자ID) REFERENCES 사용자(사용자ID),
    FOREIGN KEY (충전소ID) REFERENCES 충전소(충전소ID)
);

/*후기*/
CREATE TABLE 후기(
    사용자ID INT,
    후기번호 INT,
    충전소ID VARCHAR(45),
    충전번호 INT NOT NULL,
    평점 INT NOT NULL CHECK (평점 BETWEEN 1 AND 5),
    후기내용 VARCHAR(100),
    작성일자 DATE NOT NULL,
    PRIMARY KEY (충전소ID, 사용자ID, 충전번호, 후기번호),
    FOREIGN KEY (사용자ID) REFERENCES 사용자(사용자ID),
    FOREIGN KEY (사용자ID, 충전소ID, 충전번호) REFERENCES 사용내역(사용자ID, 충전소ID, 충전번호)
);

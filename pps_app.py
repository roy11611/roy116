"""
한동대 PPS 캠프 보고서 제출을 도와주는 프로그램입니다.

[준비]
1. 본인 baekjoonhub의 깃헙 리포지토리를 가져와 pull 받기
2. pps_app.py와 problem_list.csv 파일을 해당 디렉토리에 추가
3. 터미널에 pip install pandas 또는 pip3 install pandas 실행해 pandas 설치
4. 아래 값 변경
USER_NAME(본인 이름)
TARGET_EXTENSIONS(파일 확장자)

[사용]
1. START_DATE(필터링 시작일), END_DATE(필터링 종료일) 값 변경해 필터링하고자 하는 일자 지정
2. pps_app.py 실행
3. 처리된 문제 목록 출력됨 -> 구글폼에 입력해 사용
4. temp_이름_날짜 폴더, 이름_날짜.zip 파일 생성 -> 구글폼에 zip 파일 제출

[주의사항]
git push 시 problem_list.csv 등의 파일이 push 되면 안되기 때문에, 아래의 .gitignore 설정 필요 (복사해 사용)

pps_app.py
problem_list.csv
*.zip
temp_*
"""

import os
import subprocess
import pandas as pd
import shutil
import zipfile
import re
from datetime import datetime

# 1. 설정부
USER_NAME = "김민성"  # 본인 이름
CSV_PATH = "problem_list.csv"
BASE_DIR = "."

# 지원할 파일 확장자 목록 (추가 가능)
TARGET_EXTENSIONS = ['.c', '.C', '.cpp', '.cc', '.cxx', '.java', '.py']

# 필터링 기간 설정 (YYYYMMDD 형식)
START_DATE = "20260203"  # 시작일
END_DATE = "20260204"  # 종료일

# 임시 폴더명 설정
today_str = datetime.now().strftime('%Y%m%d')
TEMP_DIR = f"./temp_{USER_NAME}_{today_str}"

# 2. Git 커밋 날짜 추출 함수


def get_git_commit_date(file_path):
    try:
        result = subprocess.run(
            ['git', 'log', '-1', '--format=%at', file_path],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
            check=True
        )
        if result.stdout.strip():
            timestamp = int(result.stdout.strip())
            return datetime.fromtimestamp(timestamp).strftime('%Y%m%d')
    except Exception:
        return None
    return None

# 3. URL에서 고유 ID 추출 함수


def extract_id_from_url(url):
    if pd.isna(url) or str(url).strip() == "":
        return None
    return str(url).strip().rstrip('/').split('/')[-1]


# 4. CSV 로드 및 매핑
df = pd.read_csv(CSV_PATH, skiprows=1)
url_id_to_sheet_id = {
    extract_id_from_url(row['URL2']): str(row['#']).strip()
    for _, row in df.iterrows() if extract_id_from_url(row['URL2'])
}

# 임시 폴더 초기화
if os.path.exists(TEMP_DIR):
    shutil.rmtree(TEMP_DIR)
os.makedirs(TEMP_DIR)

print(f"--- 리팩토링 시작 (확장자: {', '.join(TARGET_EXTENSIONS)}) ---")

# 5. 파일 탐색 및 처리
processed_ids = []  # 문제 번호를 담을 리스트
count = 0

for root, dirs, files in os.walk(BASE_DIR):
    if TEMP_DIR in root or ".git" in root:
        continue

    for file in files:
        file_ext = os.path.splitext(file)[1].lower()
        if file_ext in TARGET_EXTENSIONS:
            file_path = os.path.join(root, file)
            parent_dir = os.path.basename(root)
            match = re.search(r'(\d+)', parent_dir)

            if match:
                url_id = match.group(1)
                sheet_id = url_id_to_sheet_id.get(url_id)

                if sheet_id:
                    file_date = get_git_commit_date(file_path)
                    if not file_date:
                        file_date = datetime.fromtimestamp(
                            os.path.getmtime(file_path)).strftime('%Y%m%d')

                    # 날짜 필터링
                    is_in_range = True
                    if START_DATE and file_date < START_DATE:
                        is_in_range = False
                    if END_DATE and file_date > END_DATE:
                        is_in_range = False

                    if is_in_range:
                        new_name = f"{sheet_id}_{USER_NAME}_{file_date}{file_ext}"
                        shutil.copy(file_path, os.path.join(
                            TEMP_DIR, new_name))

                        # [기능 추가] 처리된 문제 번호 수집
                        if sheet_id not in processed_ids:
                            processed_ids.append(sheet_id)

                        count += 1

# 6. 최종 결과 출력 및 압축
if count > 0:
    processed_ids.sort()
    summary_list = ",".join(processed_ids)

    print("\n" + "="*50)
    print("처리된 문제 목록:")
    print(summary_list)
    print("="*50 + "\n")

    zip_name = f"{USER_NAME}_{today_str}.zip"
    with zipfile.ZipFile(zip_name, 'w') as movie_zip:
        for f in os.listdir(TEMP_DIR):
            movie_zip.write(os.path.join(TEMP_DIR, f), f)
    print(f"--- 작업 완료: {zip_name} (총 {count}개 파일) ---")
else:
    print("조건에 맞는 파일이 없습니다.")

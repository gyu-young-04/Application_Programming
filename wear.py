import tensorflow as tf             # 텐서플로 라이브러리 호출
from tensorflow import keras        # 텐서플로 안의 케라스 API 호출
#케라스는 딥러닝모델에서 레이어에서의 뉴런 성격을 결정
# 뉴런구조 , 활성화함수 설정 , 손실함수 , optimizer
import numpy as np                  # 수치 계산을 위한 넘파이 호출
# 일반리스트는 for문으로 돌려서 하나하나 계산하지만 numpy 는 벡터화연산으로 병렬처리함
import matplotlib.pyplot as plt     # 데이터 시각화를 위한 맷플롯립 호출

# 1. 데이터셋 불러오기
fashion_mnist = keras.datasets.fashion_mnist # 케라스에 내장된 패션 MNIST 데이터셋 선택
# 7만개의 28*28픽셀의 그림데이터 받아옴
(train_images, train_labels), (test_images, test_labels) = fashion_mnist.load_data() # 학습용/테스트용 이미지와 라벨 로드
# 나눠진상태로 데이터를 반환하는데 6만 / 1만으로 고정해서 데이터셋 제작자가 배포함
# images 에는 [60000][28][28] 의 이미지 데이터가, labels 는 [60000] 의 정답이
# 2. 클래스 이름 설정 (라벨 숫자가 0~9이므로 사람이 읽기 좋게 변환하기 위함)
class_names = ['T-shirt/top', 'Trouser', 'Pullover', 'Dress', 'Coat', 
               'Sandal', 'Shirt', 'Sneaker', 'Bag', 'Ankle boot']

# 3. 데이터 전처리 (정규화)
# 0~255 사이의 픽셀 값을 0.0~1.0 사이의 실수 값으로 변환하여 학습 효율 증대
train_images = train_images / 255.0  
test_images = test_images / 255.0 

# 4. 신경망 모델 설계 (두뇌 구조 만들기)
model = keras.Sequential([
    #레이어를 순서대로 쌓는 모델구조
    # 28x28의 2차원 이미지를 784개의 1차원 배열로 평평하게 펼침
    keras.layers.Flatten(input_shape=(28, 28)), 
    #데이터를 차원변경만 이루어지게함
    #가중치 행렬과 병렬적으로 깔끔하게 곱하기 위해서 1차원으로 변경한것
    #입력뉴런 784개
    
    # 128개의 뉴런을 가진 은닉층. 활성화 함수로 'ReLU'를 사용 (기울기 소실 방지)
    keras.layers.Dense(128, activation='relu'), 
    #은닉층 뉴런 128개
    #가중치는 784*128 개의 연결선만큼 존재

    
    # 최종 결과물 10개(의류 종류)에 대한 확률을 출력하는 출력층. 
    # 'Softmax'를 통해 10개 값의 합이 1(100%)이 되도록 확률로 변환
    keras.layers.Dense(10, activation='softmax') 
    #가중치는 128*10 개의 연결선만큼 존재

    # softmax 가 아닌 128개의 특징벡터를 추출한다면 그건 이미지 특징 추출을 한것임
])

# 5. 모델 컴파일 (학습 전략 설정)
model.compile(
    optimizer='adam',                         # 가중치 수정을 위한 똑똑한 도구 'Adam' 사용
    loss='sparse_categorical_crossentropy',    # 정답과 예측값 사이의 오차를 계산하는 손실함수
    metrics=['accuracy']                      # 모델의 성능 지표로 '정확도'를 사용
)
import os

if os.path.exists('my_fashion_model.keras'):
    # 파일이 있으면 학습된 가중치를 불러옴 (컴파일된 모델에 덮어쓰기)
    model = keras.models.load_model('my_fashion_model.keras')
    print("\n[알림] 저장된 모델을 불러왔습니다. 학습을 건너뜁니다.")
else:
    # 파일이 없으면 처음으로 학습을 진행
    print("\n[알림] 저장된 모델이 없습니다. 학습을 시작합니다.")
    model.fit(train_images, train_labels, epochs=10)
    model.save('my_fashion_model.keras')
    print("[알림] 학습 완료 및 모델 저장 성공!")
# -----------------------

# 7. 모델 평가 (실전 테스트)
# 학습에 쓰지 않은 10,000개의 테스트 이미지로 얼마나 잘 맞히는지 확인
print("\n--- 모델 평가 ---")
test_loss, test_acc = model.evaluate(test_images,  test_labels, verbose=2)
print(f'\n최종 테스트 정확도: {test_acc:.4f}')

# 8. 예측 확인 (실제로 한 번 맞춰보기)
# 10,000개의 테스트 이미지에 대해 어떤 의류인지 확률 계산
predictions = model.predict(test_images)

# 첫 번째 테스트 이미지에 대한 예측 결과 확인
index = 6 # 확인할 이미지 번호
predicted_label = np.argmax(predictions[index]) # 확률이 가장 높은 인덱스(숫자) 반환
true_label = test_labels[index]                 # 실제 정답 라벨

print(f'\n{index}번 이미지 예측: {class_names[predicted_label]} (확률: {np.max(predictions[index])*100:.2f}%)')
print(f'실제 정답: {class_names[true_label]}')

# 9. 예측 결과 시각화 (이미지로 보기)
plt.figure()
plt.imshow(test_images[index], cmap=plt.cm.binary) # 흑백으로 이미지 출력
plt.title(f"Pred: {class_names[predicted_label]} / True: {class_names[true_label]}")
plt.grid(False)
plt.savefig('result.png') 
print("결과 이미지가 result.png로 저장되었습니다.")
# 리눅스 환경이라 텍스트 전용 터미널이기에 이미지가 안뜨는것
# 그래서 이미지파일로 저장하고 확인하기
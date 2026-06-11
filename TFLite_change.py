import tensorflow as tf

# 1. 저장된 모델 불러오기
model = tf.keras.models.load_model('my_mnist_model.keras')

# 2. TFLite Converter 설정
converter = tf.lite.TFLiteConverter.from_keras_model(model)

# 3. 모델 변환
tflite_model = converter.convert()

# 4. .tflite 파일로 저장
with open('model.tflite', 'wb') as f:
    f.write(tflite_model)

print("model.tflite 변환 완료!")
class SensorUltrasonico {
  private:
    int trigPin;
    int echoPin;
    long duration;
    float distance;

  public:
    SensorUltrasonico(int tPin, int ePin) {
      trigPin = tPin;
      echoPin = ePin;
      pinMode(trigPin, OUTPUT);
      pinMode(echoPin, INPUT);
    }

    float medirDistancia() {
      digitalWrite(trigPin, LOW);  
      delayMicroseconds(2);  
      digitalWrite(trigPin, HIGH);  
      delayMicroseconds(10);  
      digitalWrite(trigPin, LOW);  

      duration = pulseIn(echoPin, HIGH);  
      distance = duration * 0.034 / 2;
      return distance;
    }
};

class LED {
  private:
    int pin;
    int pwmValue;

  public:
    LED(int p) {
      pin = p;
      pinMode(pin, OUTPUT);
      pwmValue = 0;
    }

    void controlarIntensidad(float distance) {
      if (distance < 5) {
        pwmValue = 255;
        analogWrite(pin, pwmValue);
      } else {
        pwmValue = 0;
        analogWrite(pin, pwmValue);
      }
    }

    void controlarSegundoLED(float distance) {
      if (distance >= 5 && distance < 15) {
        pwmValue = 128;
        analogWrite(pin, pwmValue);
      } else {
        pwmValue = 0;
        analogWrite(pin, pwmValue);
      }
    }

    void controlarTercerLED(float distance) {
      if (distance >= 15 && distance < 30) {
        pwmValue = 64;
        analogWrite(pin, pwmValue);
      } else {
        pwmValue = 0;
        analogWrite(pin, pwmValue);
      }
    }

    int obtenerPWM() {
      return pwmValue;
    }
};

SensorUltrasonico sensor(2, 15);
LED led1(17);
LED led2(5); 
LED led3(18); 

unsigned long previousMillis = 0;
const long interval = 100;

void setup() {
  Serial.begin(9600);
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    float distance = sensor.medirDistancia();
    
    led1.controlarIntensidad(distance);
    led2.controlarSegundoLED(distance);
    led3.controlarTercerLED(distance);

    Serial.print("Distancia: ");
    Serial.print(distance, 2);
    Serial.print(" cm | LED 1: ");
    Serial.print(led1.obtenerPWM());
    Serial.print(" | LED 2: ");
    Serial.print(led2.obtenerPWM());
    Serial.print(" | LED 3: ");
    Serial.println(led3.obtenerPWM());

    if (distance < 5) {
      Serial.println("LED 1 encendido con brillo máximo");
    } else if (distance >= 5 && distance < 15) {
      Serial.println("LED 2 encendido con brillo medio");
    } else if (distance >= 15 && distance < 30) {
      Serial.println("LED 3 encendido con brillo bajo");
    } else {
      Serial.println("Todos los LEDs apagados");
    }
  }
}

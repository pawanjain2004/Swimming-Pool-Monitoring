/*
  ORP, pH, turbidity, and DS18B20 on Arduino Nano.
  Sends one data line to the ESP32 on every sample.
  ORP, pH, turbidity, and temperature are each the average of the last 8 readings.

  ORP calibration is the Seeed Studio sequence:
    CAL stays HIGH while the startup offset is captured,
    then CAL goes LOW and that offset is subtracted.

  ORP:
    VCC -> 5V
    GND -> GND
    SIG -> A1
    CAL -> D4

  pH:
    5V  -> 5V
    GND -> GND
    OUT -> A0

  Turbidity:
    VCC -> 5V
    GND -> GND
    OUT -> A2

  DS18B20:
    VCC  -> 5V
    GND  -> GND
    DATA -> D2
    4.7k resistor from D2 to 5V

  ESP32 link (9600 baud):
    Nano D5  -> 1k -> ESP32 GPIO 16, and 2k from GPIO 16 to GND
    ESP32 GPIO 17 -> Nano D6
    GND -> GND

  Libraries required:
    OneWire (Paul Stoffregen)
    DallasTemperature (Miles Burton)

  Board: Arduino Nano
  Serial Monitor: 9600 baud
*/

#include <OneWire.h>
#include <DallasTemperature.h>
#include <SoftwareSerial.h>

SoftwareSerial espLink(6, 5);  // RX = D6, TX = D5

#define VOLTAGE 4.0      // measured voltage on the Nano 5V pin. Seeed used 3.37 on a 3.3V board.
#define LED 13
#define ArrayLenth 40    // samples kept. 40 samples * 20 ms = 0.8 s
#define orpPin A1        // SIG
#define calPin 4         // CAL
#define phPin A0         // pH OUT
#define PH_OFFSET 0.00   // set this in pH 7 buffer so the print shows 7.00
#define turbPin A2       // turbidity OUT
#define tempPin 2        // DS18B20 data
#define SMOOTH_COUNT 8   // past readings averaged before they are shown or sent

OneWire oneWire(tempPin);
DallasTemperature tempSensor(&oneWire);

double orpValue;
int offset = 0;
bool is_calibrated = false;
int wait_count = 5;
int orpArray[ArrayLenth];
int orpArrayIndex = 0;

double phValue;
double phVoltage;
int phArray[ArrayLenth];
int phArrayIndex = 0;

double turbVoltage;
double turbNtu;
int turbArray[ArrayLenth];
int turbArrayIndex = 0;

float temperatureC = DEVICE_DISCONNECTED_C;

double avergearray(int* arr, int number);
double smoothPush(int channel, double value);
void sendToEsp(double orp, double ph, double turb, bool hasTemp, double temp);

void setup(void) {
  Serial.begin(9600);
  espLink.begin(9600);
  pinMode(LED, OUTPUT);
  pinMode(calPin, OUTPUT);
  digitalWrite(calPin, HIGH);

  tempSensor.begin();
  tempSensor.setWaitForConversion(false);
  tempSensor.requestTemperatures();

  Serial.println(F("ORP + pH + turbidity + DS18B20"));
  Serial.println(F("ORP SIG=A1  CAL=D4  pH=A0  Turbidity=A2  DS18B20=D2"));
  Serial.println(F("CAL is HIGH. Offset is captured after a few seconds."));
}

void loop(void) {
  static unsigned long orpTimer = millis();
  static unsigned long printTime = millis();

  if (millis() - orpTimer >= 20) {
    orpTimer = millis();
    orpArray[orpArrayIndex++] = analogRead(orpPin);
    if (orpArrayIndex == ArrayLenth) {
      orpArrayIndex = 0;
    }
    orpValue = ((30 * (double)VOLTAGE * 1000) -
                (75 * avergearray(orpArray, ArrayLenth) * VOLTAGE * 1000 / 1024)) /
                   75 -
               offset;

    phArray[phArrayIndex++] = analogRead(phPin);
    if (phArrayIndex == ArrayLenth) {
      phArrayIndex = 0;
    }
    phVoltage = avergearray(phArray, ArrayLenth) * VOLTAGE / 1024.0;
    phValue = 3.5 * phVoltage + PH_OFFSET;

    turbArray[turbArrayIndex++] = analogRead(turbPin);
    if (turbArrayIndex == ArrayLenth) {
      turbArrayIndex = 0;
    }
    double turbAverage = avergearray(turbArray, ArrayLenth);
    turbVoltage = turbAverage * VOLTAGE / 1024.0;
    // NTU curve is published for a 5V module. The sensor output scales
    // with its supply, so the ADC count is mapped through that 5V curve.
    double curveVoltage = turbAverage * 5.0 / 1024.0;
    turbNtu = -1120.4 * curveVoltage * curveVoltage + 5742.3 * curveVoltage - 4352.9;
    if (turbNtu < 0) {
      turbNtu = 0;
    }
  }

  if (millis() - printTime >= 800) {
    printTime = millis();

    temperatureC = tempSensor.getTempCByIndex(0);
    tempSensor.requestTemperatures();

    bool justSetOffset = false;
    if (!is_calibrated) {
      if (wait_count == 0) {
        offset += (int)orpValue;
        is_calibrated = true;
        justSetOffset = true;
        digitalWrite(calPin, LOW);
        Serial.print(F("offset: "));
        Serial.print((int)offset);
        Serial.println(F(" mV"));
      }
      wait_count--;
    }

    // The offset sample is still the pre-calibration reading, so it is
    // left out of the average. Later samples are the running value.
    if (is_calibrated && !justSetOffset) {
      double shownOrp = smoothPush(0, orpValue);
      double shownPh = smoothPush(1, phValue);
      double shownTurb = smoothPush(2, turbNtu);
      bool tempOk = temperatureC != DEVICE_DISCONNECTED_C;
      double shownTemp = temperatureC;
      if (tempOk) {
        shownTemp = smoothPush(3, temperatureC);
      }

      Serial.print(F("ORP: "));
      Serial.print((int)shownOrp);
      Serial.print(F(" mV | ADC: "));
      Serial.print(analogRead(orpPin));
      Serial.print(F(" | "));
      digitalWrite(LED, !digitalRead(LED));

      Serial.print(F("pH: "));
      Serial.print(shownPh, 2);
      Serial.print(F(" | pH voltage: "));
      Serial.print(phVoltage, 3);
      Serial.println(F(" V"));

      Serial.print(F("Turbidity: "));
      Serial.print(shownTurb, 1);
      Serial.print(F(" NTU | voltage: "));
      Serial.print(turbVoltage, 3);
      Serial.print(F(" V | Temp: "));
      if (!tempOk) {
        Serial.println(F("no DS18B20 (check D2 and the 4.7k resistor)"));
      } else {
        Serial.print(shownTemp, 1);
        Serial.println(F(" C"));
      }

      sendToEsp(shownOrp, shownPh, shownTurb, tempOk, shownTemp);
    }
  }
}

double smoothPush(int channel, double value) {
  static double values[4][SMOOTH_COUNT];
  static int index[4];
  static int count[4];

  values[channel][index[channel]] = value;
  index[channel] = (index[channel] + 1) % SMOOTH_COUNT;
  if (count[channel] < SMOOTH_COUNT) {
    count[channel]++;
  }

  double sum = 0;
  for (int i = 0; i < count[channel]; i++) {
    sum += values[channel][i];
  }
  return sum / count[channel];
}

void sendToEsp(double orp, double ph, double turb, bool hasTemp, double temp) {
  espLink.print(F("DATA,"));
  espLink.print((int)orp);
  espLink.print(',');
  espLink.print(ph, 2);
  espLink.print(',');
  espLink.print(turb, 1);
  espLink.print(',');
  if (!hasTemp) {
    espLink.print(F("nan"));
  } else {
    espLink.print(temp, 1);
  }
  espLink.println();
}

// Seeed's average: drop the lowest and highest sample.
double avergearray(int* arr, int number) {
  int i;
  int max, min;
  double avg;
  long amount = 0;

  if (number <= 0) {
    return 0;
  }
  if (number < 5) {
    for (i = 0; i < number; i++) {
      amount += arr[i];
    }
    avg = amount / number;
    return avg;
  }

  if (arr[0] < arr[1]) {
    min = arr[0];
    max = arr[1];
  } else {
    min = arr[1];
    max = arr[0];
  }
  for (i = 2; i < number; i++) {
    if (arr[i] < min) {
      amount += min;
      min = arr[i];
    } else {
      if (arr[i] > max) {
        amount += max;
        max = arr[i];
      } else {
        amount += arr[i];
      }
    }
  }
  avg = (double)amount / (number - 2);
  return avg;
}

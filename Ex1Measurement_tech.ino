/*Example sensor code from Arduino page by SparkFun merged with filters : bc of the fact that someone took the original model:))
instead of using the Ultrasonic lib we just rawdog the signal with the values from the example code and define whatever we need in the code itself,
pzr600 
WZ
*/
const int trigPin = 9;
const int echoPin = 10;

float duration, distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
}
float range_previous = 0;
void loop() {
  int rn = range_noise();  //range+noise 
  int r = range(); //pure range
  float rb = (float)rn*0.2 + range_previous*0.8; //binominal filtering noise & range
    range_previous = rb; //update previous value for filtering
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = (duration*.0343)/2;
  Serial.print("range_with_added_noise:");
  Serial.print(rn); 
  Serial.print(", ");
  Serial.print(" range_&_noise_with_binominal_filtering:");
  Serial.print(rb); 
   Serial.print(", ");
  Serial.print("Range:");
  Serial.println(r); 

  delay(100);
}
int range() {
  return distance;
}

int range_noise(){
  return distance + random(10);
}
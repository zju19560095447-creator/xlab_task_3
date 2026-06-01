#include <Arduino.h>

const int PASSWORD_PIN = 23;
const String PASSWORD[] = {"AA", "BB", "CC", "AA"};
const int PASSWORD_LEN = 4;

void setup() {
    Serial.begin(115200);
    pinMode(PASSWORD_PIN, OUTPUT);
    digitalWrite(PASSWORD_PIN, LOW);
    Serial.println("\n密码箱准备就绪，请输入密码（四行）：");
}

void loop() {
    String password[PASSWORD_LEN];
    bool correct = true;
    
    // 接收四行密码
    for (int i = 0; i < PASSWORD_LEN; i++) {
        Serial.print("输入第");
        Serial.print(i + 1);
        Serial.print("行: ");
        
        // 等待输入
        while (!Serial.available()) {
            delay(10);
        }
        
        // 读取一行
        String input = Serial.readStringUntil('\n');
        input.trim();  // 去掉首尾空格
        
        password[i] = input;
        Serial.println(input);
        
        // 检查是否匹配，一旦出错立即停止
        if (input != PASSWORD[i]) {
            correct = false;
            break;  // 立即退出，不继续接收
        }
    }
    
    // 输出结果
    delay(500);
    if (correct) {
        Serial.println("\n========================================");
        Serial.println("密码正确！");
        Serial.println("========================================\n");
        digitalWrite(PASSWORD_PIN, HIGH);  // 引脚持续高电平
    } else {
        Serial.println("\n========================================");
        Serial.println("密码错误！");
        Serial.println("========================================\n");
        digitalWrite(PASSWORD_PIN, LOW);
    }
    
    delay(1000);
}
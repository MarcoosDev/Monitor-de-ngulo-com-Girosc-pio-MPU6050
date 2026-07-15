# Monitor de Ângulo com Giroscópio MPU6050

Um projeto de monitoramento de ângulos em tempo real usando o acelerômetro/giroscópio MPU6050 com display LCD 16x2 em um ESP32-C3. Perfeito para aplicações de monitoramento de inclinação, controle de posição angular e prototipagem com microcontroladores.

## Funcionalidades

- **Leitura em Tempo Real**: Monitora ângulos nos três eixos (X, Y, Z) continuamente
- **Calibração Automática**: Calibra automaticamente o giroscópio ao inicializar
- **Integração de Dados**: Utiliza integração dos dados angulares para obter ângulos absolutos
- **Display LCD**: Exibição dos ângulos em tempo real em um display LCD 16x2 via I2C
- **Baixa Latência**: Comunicação eficiente via I2C com o sensor
- **Fácil Integração**: Classe encapsulada para uso simples em seus projetos

## Hardware Necessário

| Componente | Especificação |
|-----------|---------------|
| Microcontrolador | ESP32-C3 DevKit M1 |
| Sensor de Movimento | MPU6050 (Acelerómetro + Giroscópio) |
| Display LCD | 16x2 com interface I2C |
| Conexão I2C | SDA (GPIO 8), SCL (GPIO 9) no ESP32-C3 |

## Pinagem

### ESP32-C3 para MPU6050 e LCD
```
ESP32-C3     →    MPU6050/LCD I2C
GPIO 8 (SDA) →    SDA
GPIO 9 (SCL) →    SCL
GND          →    GND
5V (ou 3.3V) →    VCC
```

**Endereços I2C:**
- LCD: `0x27` (ajuste conforme seu módulo I2C)
- MPU6050: `0x68` (padrão)

## Instalação e Uso

### Pré-requisitos
- [PlatformIO](https://platformio.org/) instalado
- Arduino IDE ou VS Code com extensão PlatformIO

### Passos para Setup

1. **Clone ou baixe o repositório**
   ```bash
   git clone https://github.com/MarcoosDev/Monitor-de-ngulo-com-Girosc-pio-MPU6050
   cd monitor-de-angulo
   ```

2. **Instale as dependências**
   ```bash
   platformio lib install marcoschwartz/LiquidCrystal_I2C
   ```

3. **Configure a porta COM**
   Edite o arquivo `platformio.ini` e ajuste:
   ```ini
   monitor_port = COM5  ; Altere para a porta correta do seu sistema
   ```

4. **Compile e faça upload**
   ```bash
   platformio run --target upload
   ```

5. **Monitore a saída**
   ```bash
   platformio device monitor
   ```

## Classe MPU6050Sensor

### Métodos Públicos

#### `bool begin()`
Inicializa o sensor MPU6050 e realiza calibração automática.

**Retorno:** `true` se bem-sucedido, `false` caso contrário

```cpp
if (!gyro.begin()) {
    Serial.println("Falha ao inicializar o sensor!");
}
```

#### `void update()`
Atualiza as leituras dos ângulos. Deve ser chamada continuamente no `loop()`.

```cpp
void loop() {
    gyro.update();
    // use getAngleX(), getAngleY(), getAngleZ()
}
```

#### `float getAngleX()`, `float getAngleY()`, `float getAngleZ()`
Retorna o ângulo atual em cada eixo (em graus).

```cpp
float x = gyro.getAngleX();  // Ângulo em torno do eixo X
float y = gyro.getAngleY();  // Ângulo em torno do eixo Y
float z = gyro.getAngleZ();  // Ângulo em torno do eixo Z
```

#### `void resetAngle()`
Reseta todos os ângulos para zero.

```cpp
gyro.resetAngle();  // X=0, Y=0, Z=0
```

#### `void calibrate()`
Recalibra os offsets do giroscópio (chamada automaticamente em `begin()`).

## Importante: Drift do Giroscópio

Este projeto utiliza **integração de dados do giroscópio** para calcular ângulos. Giroscópios apresentam uma característica chamada **"drift"** (deriva), que é um problema bem conhecido em sistemas de inércia.

### O que é Drift?

O drift é o acúmulo gradual de erros nas medições do giroscópio ao longo do tempo. Pequenos erros de leitura, ruído do sensor e imperfeições na calibração se acumulam, causando variação progressiva do ângulo medido mesmo quando o sensor está estacionário.

### Causas Principais
- **Acúmulo de erros ao integrar**: Erros pequenos se multiplicam com o tempo
- **Variação de temperatura**: Afeta a precisão do sensor
- **Ruído do sensor**: Leituras imprecisas que se acumulam
- **Offsets não ideais**: Calibração imperfeita

### Como Mitigar o Drift

1. **Calibração Periódica**: Chame `calibrate()` regularmente quando o sensor estiver em repouso
   ```cpp
   if (buttonPressed) {
       gyro.calibrate();
       gyro.resetAngle();
   }
   ```

2. **Combinar com Acelerômetro**: Para aplicações que requerem mais precisão, integre dados do acelerômetro para corrigir drift
   ```cpp
   // O acelerômetro mede gravidade e é mais estável em baixas velocidades
   // Use complementary filter para combinar giroscópio + acelerómetro
   ```

3. **Reset Periódico**: Se adequado para sua aplicação
   ```cpp
   gyro.resetAngle();  // Reset quando necessário
   ```

4. **Limitar Tempo de Operação**: Em aplicações críticas, resete periodicamente

5. **Usar Filtros**: Implemente um **Complementary Filter** ou **Kalman Filter** para melhor precisão

### Exemplo de Complementary Filter (opcional)

Para reduzir significativamente o drift, você pode implementar um complementary filter que combina dados do giroscópio com o acelerômetro:

```cpp
// Leitura do acelerômetro + cálculo do ângulo
float accelAngleX = atan2(accelY, accelZ) * 180.0 / PI;

// Combinação: 95% giroscópio (rápido) + 5% acelerômetro (estável)
angleX = 0.95 * angleX + 0.05 * accelAngleX;
```

## Exemplo de Uso Completo

```cpp
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <sensor_giroscopio.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
MPU6050Sensor gyro;

void setup() {
    Serial.begin(115200);
    Wire.begin(8, 9);
    
    lcd.init();
    lcd.backlight();
    
    if (gyro.begin()) {
        Serial.println("Sensor inicializado com sucesso!");
    } else {
        Serial.println("Erro ao inicializar o sensor!");
    }
    
    lcd.print("Inicializado!");
}

void loop() {
    gyro.update();
    
    // Exibir ângulos no LCD
    lcd.setCursor(0, 0);
    lcd.printf("X:%5.1f  Y:%5.1f", gyro.getAngleX(), gyro.getAngleY());
    
    lcd.setCursor(0, 1);
    lcd.printf("Z:%5.1f", gyro.getAngleZ());
    
    // Exibir em Serial para debug
    Serial.print("X: ");
    Serial.print(gyro.getAngleX());
    Serial.print(" Y: ");
    Serial.print(gyro.getAngleY());
    Serial.print(" Z: ");
    Serial.println(gyro.getAngleZ());
    
    delay(100);
}
```

## Conceitos Técnicos

### Integração de Dados Angulares

O cálculo dos ângulos é feito através de integração numérica:

```
Ângulo(t) = Ângulo(t-1) + AngularVelocity × Δt
```

Onde:
- `AngularVelocity` é lida do giroscópio em °/s
- `Δt` é o intervalo de tempo desde a última leitura

### Fatores de Escala

O MPU6050 em sua configuração padrão (±250°/s) possui fator de escala de **131 LSB/°/s**, conforme usado no código.

## Troubleshooting

| Problema | Solução |
|---------|---------|
| Sensor não inicializa | Verifique conexão I2C, endereço do sensor (0x68) e voltagem |
| Display em branco/sem dados | Ajuste endereço I2C do LCD (0x27), teste com código de scan I2C |
| Ângulos aumentando infinitamente | Drift normal do giroscópio, calibre periodicamente |
| Leituras muito barulhentas | Aumente delay entre leituras ou implemente filtro |
| Taxa de atualização lenta | Reduza delay no `loop()` ou otimize comunicação I2C |

## Referências

- [MPU6050 Datasheet](https://invensense.tdk.com/products/motion-tracking/6-axis/)
- [PlatformIO Documentation](https://docs.platformio.org/)
- [Arduino I2C Reference](https://www.arduino.cc/en/Reference/Wire)
- Complementary Filter: https://www.pieter-jan.com/project/calibrating-a-magnetometer/

## Licença

Este projeto está disponível sob a licença MIT. Sinta-se livre para usar, modificar e distribuir.

---

## Créditos

**Desenvolvido por:** MarcoosDev
**Versão:** 1.0  
**Data:** 2026

Este projeto foi criado como ferramenta educacional e para prototipagem com microcontroladores. Sugestões e melhorias são bem-vindas!

Para dúvidas, issues ou contribuições, abra uma [issue](../../issues) no repositório.

---

**Aproveite seu monitor de ângulo!**

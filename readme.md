# Vinheria Agnello — Sistema de Monitoramento Ambiental

## Descrição do Projeto

Este projeto foi desenvolvido para a Vinheria Agnello com o objetivo de monitorar as condições ambientais do espaço de armazenamento de vinhos. A exposição inadequada à luz, temperaturas fora da faixa ideal e níveis incorretos de umidade podem comprometer diretamente a qualidade dos vinhos armazenados.

O sistema utiliza um sensor LDR, um sensor DHT22 e um display LCD conectados ao Arduino para realizar leituras contínuas do ambiente e indicar o estado atual por meio de LEDs, buzzer e exibição em tempo real no display.

## Funcionamento

O sensor LDR realiza a leitura da intensidade luminosa, gerando valores analógicos entre 0 e 1023. O sensor DHT22 mede a temperatura em graus Celsius e a umidade relativa do ar em porcentagem. Esses valores são interpretados pelo Arduino e classificados em três níveis:

- Valores dentro da faixa ideal indicam ambiente adequado
- Valores próximos aos limites indicam situação de alerta
- Valores fora da faixa aceitável indicam condição crítica

Para cada situação, o sistema responde da seguinte forma:

- **Ambiente adequado:** LED verde aceso, display exibe status OK
- **Situação de alerta:** LED amarelo aceso, display exibe aviso
- **Condição crítica:** LED vermelho aceso, buzzer acionado por 3 segundos e display exibe alerta

O display LCD alterna automaticamente entre três telas — temperatura, umidade e luminosidade — atualizando os valores a cada ciclo de leitura.

### Faixas de referência

| Variável           | OK            | Alerta                    | Crítico                       |
|--------------------|---------------|---------------------------|-------------------------------|
| Temperatura        | 10°C – 15°C   | 8°C – 10°C ou 15°C – 18°C | abaixo de 8°C ou acima de 18°C|
| Umidade            | 50% – 70%     | 40% – 50% ou 70% – 80%    | abaixo de 40% ou acima de 80% |
| Luminosidade (LDR) | abaixo de 250 | 250 – 500 | acima de 500  |

## Componentes Utilizados

- Arduino Uno
- Sensor DHT22 (temperatura e umidade)
- Sensor LDR (luminosidade)
- Display LCD 16x2 com módulo I2C
- 3 LEDs (verde, amarelo e vermelho)
- Resistores
- Buzzer
- Protoboard
- Jumpers

## Estrutura do Sistema

O LDR está conectado à entrada analógica A0. O sensor DHT22 está conectado ao pino digital 6. O display LCD utiliza comunicação I2C, com SDA no pino A4 e SCL no pino A5. Os LEDs estão conectados aos pinos digitais 8, 9 e 10, e o buzzer ao pino 7.

O Arduino realiza leituras contínuas dos sensores e, com base em limites previamente definidos, controla os dispositivos de saída e atualiza as informações no display.

## Bibliotecas Necessárias

Instalar via **Ferramentas → Gerenciar Bibliotecas** na Arduino IDE:

- `LiquidCrystal I2C` — Frank de Brabander
- `DHT sensor library` — Adafruit (instalar junto com dependências)

## Instruções para Execução

1. Montar o circuito no Wokwi ou na placa Arduino Uno conforme a pinagem descrita
2. Instalar as bibliotecas listadas acima
3. Inserir o código no Arduino IDE e fazer o upload
4. Iniciar a simulação ou energizar a placa
5. Variar a luminosidade do LDR e a temperatura/umidade do DHT22
6. Observar a resposta do sistema pelos LEDs, buzzer e display LCD

## Integrantes
   Mateus Alves Borges        RM 571424
   Arthur de Sá               RM 569526
   Anthony Leal Monteiro      RM 569616
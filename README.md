# 🍳 Projeto Fogão Seguro com ESP32, MQTT e Home Assistant

Este projeto de IoT monitora a segurança de um fogão residencial utilizando um **ESP32** simulado no **Wokwi**, comunicando-se via protocolo **MQTT** com um broker na nuvem da **AWS** para enviar alertas em tempo real para o **Home Assistant**.

## 🚀 Funcionalidades
* Detecta a presença de panelas via **Sensor Ultrassônico**.
* Monitora a temperatura do queimador via **Sensor DHT22**.
* Dispara alertas inteligentes baseados na lógica de uso do eletrodoméstico.
* Integração completa com Dashboards de Automação Residencial.

---

## 🛠️ Passo a Passo: Execução do Projeto

### Passo 1: Configuração do Ambiente (VS Code + PlatformIO)
1. Instale o **VS Code** no seu computador.
2. Na aba de extensões, instale o **PlatformIO IDE**.
3. Instale também a extensão **Wokwi Simulator**.
4. Clone este repositório e abra a pasta do projeto no VS Code. O PlatformIO baixará automaticamente as bibliotecas (`PubSubClient`, `DHT sensor library`).

### Passo 2: O Circuito no Simulador
Os arquivos de configuração da simulação local já estão inclusos na raiz do projeto:
* `diagram.json`: Contém o desenho do circuito do ESP32 com os sensores.
* `wokwi.toml`: Configuração que ativa a ponte de rede virtual para o simulador acessar a internet (`network = 'user'`).

**Para rodar:** Abra o arquivo `diagram.json`, aperte `Ctrl + Shift + P`, selecione `Wokwi: Start Simulator` e execute.

### Passo 3: Comunicação MQTT na Nuvem (AWS)
O código no arquivo `src/main.cpp` está configurado para apontar para o Broker público hospedado em uma instância EC2 na AWS:
* **Broker:** `ec2-54-20-80-213.sa-east-1.compute.amazonaws.com`
* **Tópico de Envio:** `minhacasa/fogao/status`

*Nota: Lembre-se de preencher o `mqtt_user` e `mqtt_pass` no arquivo `main.cpp` com as credenciais do seu servidor.*

### Passo 4: Integração com o Home Assistant (via Docker)
Para fazer o Home Assistant ler os dados enviados pelo ESP32 para a AWS, adicione a configuração do sensor diretamente no contêiner do Docker.

1. Acesse o terminal do seu contêiner:
   ```bash
   docker exec -it homeassistant bash ```

2. Adicione as seguintes linhas no final do arquivo configuration.yaml:
```
mqtt:
  sensor:
    - name: "Status do Fogão"
      unique_id: "fogao_seguro_projeto_iot"
      state_topic: "minhacasa/fogao/status"
      icon: "mdi:stove"
```

![Demonstração do Simulador Wokwi](images/wokwi_simulador.png)

![Painel do Home Assistant com o Status do Fogão](images/homeassistant_dashboard.png)

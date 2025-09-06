# Servidor de Áudio Multicast em C (ALSA + UDP)

## 📖 Descrição

Este programa captura áudio do dispositivo padrão do Linux via **ALSA** e transmite em tempo real usando **UDP multicast**.  
Ele é útil para streaming de áudio em rede local, por exemplo, para enviar som do PC para múltiplos dispositivos simultaneamente.

O servidor envia pacotes de áudio PCM 16-bit, estéreo, 44.1 kHz para o endereço multicast `239.0.0.1` na porta `12345`.

---

## ⚙️ Compilação

Para compilar, é necessário ter o **ALSA development library** instalado (`libasound2-dev` no Debian/Ubuntu):

```bash
sudo apt install libasound2-dev
```

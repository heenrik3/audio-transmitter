#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <alsa/asoundlib.h>

#define MULTICAST_ADDR "239.0.0.1"  // grupo multicast
#define PORT 12345
#define SAMPLE_RATE 44100
#define CHANNELS 2
#define FRAME_SIZE 1024
#define BUFFER FRAME_SIZE * CHANNELS * 2 // 16-bit samples

void setupInterrupter();

int run = 1;

void handle_sigint(int sig) {
    (void)sig;  // evita warning de variável não usada
    printf("\nEncerrando...\n");
    run = 0;
}

int main(int argc, char const *argv[])
{
    setupInterrupter();

    int sock;
    struct sockaddr_in addr;
    snd_pcm_t *capture_handle;
    snd_pcm_hw_params_t *hw_params;
    char buffer[BUFFER];
    int err;

    // ---------- Socket UDP ----------
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // define TTL (alcance do multicast, 1 = só rede local)
    unsigned char ttl = 1;
    if (setsockopt(sock, IPPROTO_IP, IP_MULTICAST_TTL, &ttl, sizeof(ttl)) < 0) {
        perror("setsockopt TTL");
        exit(1);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = inet_addr(MULTICAST_ADDR);

    // ---------- ALSA Capture ----------
    if ((err = snd_pcm_open(&capture_handle, "default", SND_PCM_STREAM_CAPTURE, 0)) < 0) {
        fprintf(stderr, "cannot open audio device (%s)\n", snd_strerror(err));
        exit(1);
    }

    snd_pcm_hw_params_malloc(&hw_params);
    snd_pcm_hw_params_any(capture_handle, hw_params);
    snd_pcm_hw_params_set_access(capture_handle, hw_params, SND_PCM_ACCESS_RW_INTERLEAVED);
    snd_pcm_hw_params_set_format(capture_handle, hw_params, SND_PCM_FORMAT_S16_LE);
    snd_pcm_hw_params_set_rate(capture_handle, hw_params, SAMPLE_RATE, 0);
    snd_pcm_hw_params_set_channels(capture_handle, hw_params, CHANNELS);
    snd_pcm_hw_params(capture_handle, hw_params);
    snd_pcm_hw_params_free(hw_params);
    snd_pcm_prepare(capture_handle);

    printf("🔊 Transmitindo áudio em %s:%d\nPressione CTRL + C para encerrar.\n", MULTICAST_ADDR, PORT);

    // ---------- Loop principal ----------
    while (run) {
        int frames = snd_pcm_readi(capture_handle, buffer, FRAME_SIZE);
        if (frames < 0) {
            snd_pcm_prepare(capture_handle);
            continue;
        }
        sendto(sock, buffer, frames * CHANNELS * 2, 0,
               (struct sockaddr*)&addr, sizeof(addr));
    }

    snd_pcm_close(capture_handle);
    close(sock);

    return 0;
}

void setupInterrupter()
{
    signal(SIGINT, handle_sigint);
}

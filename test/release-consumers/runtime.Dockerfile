FROM ubuntu:24.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    libopengl0 libglu1-mesa libfreetype6 libfontconfig1 libjpeg-turbo8 \
    libopenal1 libavformat60 libavcodec60 libavutil58 libswresample4 \
    libstdc++6 libatomic1 libx11-6 libxcursor1 libxi6 libxinerama1 libxrandr2 \
    libwayland-client0 libwayland-cursor0 libwayland-egl1 libxkbcommon0 \
    fonts-dejavu-core xvfb xauth libgl1-mesa-dri \
    && rm -rf /var/lib/apt/lists/*
RUN ! command -v node && ! command -v npm && ! command -v gcc && ! command -v g++ && ! command -v cmake
COPY payload /consumer
ENV ALSOFT_DRIVERS=null LIBGL_ALWAYS_SOFTWARE=1 PDG_CONSUMER_PROFILE=native
WORKDIR /consumer
CMD ["bash", "/consumer/check.sh"]

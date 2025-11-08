# Use the official image that bundles GCC 15
FROM gcc:15

ENV DEBIAN_FRONTEND=noninteractive
ENV VCPKG_ROOT=/opt/vcpkg
ENV PATH=$VCPKG_ROOT:$PATH
WORKDIR /workspace

# Install core build tools + python + utilities
RUN apt-get update && apt-get install -y --no-install-recommends \
    cmake \
    ninja-build \
    git \
    curl \
    zip \
    unzip \
    tar \
    build-essential \
    bash \
    wget \
    ca-certificates \
    pkg-config \
    python3 \
    python3-venv \
    python3-pip \
    xz-utils \
    && rm -rf /var/lib/apt/lists/*

# Create and activate a persistent venv for build tools (Meson/Jinja2 picks up python)
RUN python3 -m venv /opt/venv \
    && /opt/venv/bin/pip install --upgrade pip setuptools wheel jinja2

ENV PATH="/opt/venv/bin:${PATH}"

# Install vcpkg (non-interactive)
RUN git clone https://github.com/microsoft/vcpkg.git ${VCPKG_ROOT} \
    && ${VCPKG_ROOT}/bootstrap-vcpkg.sh

# Final working directory
WORKDIR /workspace

# Default to bash shell
CMD ["/bin/bash"]

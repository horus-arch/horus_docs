# The HORUS documentation build in a container: Ubuntu 24.04, Doxygen 1.9.8 and
# the pinned Python tools, the same as CI. The horus checkout is mounted at /horus.
#
# Build the image (from the root of horus_docs):
#   docker build --build-arg user=$(id -un) --build-arg uid=$(id -u) -t horus_docs .
#
# Build the site (into site/):
#   docker run --rm -v .:/docs -v ../horus:/horus horus_docs mkdocs build
#
# Live preview on http://127.0.0.1:8000/horus_docs/ (Ctrl+C stops it):
#   docker run --init --rm -it -v .:/docs -v ../horus:/horus -p 127.0.0.1:8000:8000 horus_docs \
#     mkdocs serve --dev-addr 0.0.0.0:8000

FROM ubuntu:noble

ARG user=horusdoc
ARG uid=1000

ENV DEBIAN_FRONTEND=noninteractive
ENV SHELL=/bin/bash

# Ubuntu Noble ships a user with uid 1000 (ubuntu): remove it so the host user can take the uid.
RUN if id -u $uid ; then userdel `id -un $uid` ; fi

RUN apt-get update && \
    apt-get install --no-install-recommends -y \
        doxygen \
        git \
        python3-pip && \
    rm -rf /var/lib/apt/lists/*

RUN useradd -u $uid -m $user

ENV HOME=/home/$user
ENV PATH="$HOME/.local/bin:$PATH"
ENV HORUS_SRC=/horus
ENV NO_MKDOCS_2_WARNING=1

USER $user

COPY requirements.txt ./
RUN pip3 install --no-warn-script-location --user --break-system-packages -r requirements.txt

WORKDIR /docs

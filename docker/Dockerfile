FROM ubuntu:22.04
RUN apt-get update && apt-get install -y build-essential cmake git python3 python3-venv python3-pip net-tools
# Install verilator if desired (TODO)
WORKDIR /workspace
COPY . /workspace

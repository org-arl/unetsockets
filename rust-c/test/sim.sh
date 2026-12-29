#!/bin/bash
# usage: sim.sh start <unet-home>
#        sim.sh stop

DIR="$(cd "$(dirname "$0")" && pwd)"
PIDFILE="$DIR/unet.pid"

if [ "$1" == "start" ]; then
  UNET_HOME="$2"
  if [ ! -x "$UNET_HOME/bin/unet" ]; then
    echo "unet launcher not found at $UNET_HOME/bin/unet"
    exit 1
  fi
  cd "$DIR" || exit 1
  mkdir -p logs
  "$UNET_HOME/bin/unet" "$DIR/2-node-network.groovy" > logs/stdout.txt 2>&1 &
  echo $! > "$PIDFILE"
  for _ in $(seq 60); do
    if nc -z localhost 1101 2>/dev/null && nc -z localhost 1102 2>/dev/null; then
      exit 0
    fi
    sleep 1
  done
  echo "simulation did not start; see $DIR/logs/stdout.txt"
  exit 1
fi

if [ "$1" == "stop" ]; then
  if [ -f "$PIDFILE" ]; then
    kill "$(cat "$PIDFILE")"
    rm -f "$PIDFILE"
  fi
fi

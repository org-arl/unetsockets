#!/bin/bash
# usage: sim.sh start <unet-home>
#        sim.sh stop

DIR="$(cd "$(dirname "$0")" && pwd)"
PIDFILE="$DIR/unet.pid"

listening() {
  (exec 3<>"/dev/tcp/localhost/$1") 2>/dev/null
}

stop() {
  if [ -f "$PIDFILE" ]; then
    kill "$(cat "$PIDFILE")" 2>/dev/null
    rm -f "$PIDFILE"
    for _ in $(seq 30); do
      if ! listening 1101 && ! listening 1102; then
        return
      fi
      sleep 1
    done
    echo "ports 1101 and 1102 are still in use"
    exit 1
  fi
}

usage() {
  echo "usage: sim.sh start <unet-home>"
  echo "       sim.sh stop"
  exit 2
}

if [ "$1" == "start" ]; then
  [ -n "$2" ] || usage
  UNET_HOME="$(cd "$2" 2>/dev/null && pwd)"
  if [ ! -x "$UNET_HOME/bin/unet" ]; then
    echo "unet launcher not found at $2/bin/unet"
    exit 1
  fi
  if listening 1101 || listening 1102; then
    echo "port 1101 or 1102 is in use; stop the program that uses it first"
    exit 1
  fi
  cd "$DIR" || exit 1
  mkdir -p logs
  "$UNET_HOME/bin/unet" "$DIR/2-node-network.groovy" > logs/stdout.txt 2>&1 &
  echo $! > "$PIDFILE"
  for _ in $(seq 60); do
    if listening 1101 && listening 1102; then
      exit 0
    fi
    sleep 1
  done
  echo "simulation did not start; see $DIR/logs/stdout.txt"
  stop
  exit 1
fi

if [ "$1" == "stop" ]; then
  stop
  exit 0
fi

usage

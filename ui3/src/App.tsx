import React, {useEffect} from 'react';
import './App.css';
import useWebSocket from "react-use-websocket";
import Update from './models/Update';
import { Outlet } from "react-router-dom";
import {initialState, useTracked} from './state';
import {Col, Menu, Row} from 'antd';
import { useNavigate } from "react-router-dom";
import GraphPoint from "./models/GraphPoint";
import StateUpdate from "./models/StateUpdate";
import GNSSPosition from "./models/GNSSPosition";
import Init from "./models/Init";
import BackendError from "./models/BackendError";


const GOOD_DEVIATION_THRESHOLD = 10

function App() {

  const [state, setState] = useTracked();
  const navigate = useNavigate();

  const updateState = (data: StateUpdate) => {
    const depthPoint = {
      x: Math.round(data.progress),
      y: data.depth
    } as GraphPoint;

    const LRPoint = {
      x: Math.round(data.progress),
      y: data.hd
    } as GraphPoint;

    setState((s) => {
      return {
        ...s,
        tunneledDepthCurve: [...s.tunneledDepthCurve, depthPoint],
        tunneledLRCurve: [...s.tunneledLRCurve, LRPoint],
        absPath: [...s.absPath, {lat: data.lat, long: data.long}],
        lastUpdate: data.timestamp,
        currentLRDeviation: data.hd,
        currentDepthDeviation: data.dd,
        tunneledDistance: data.progress,
        targetDistance: data.targetDistance
      }
    });
  }

  const setStartPoint = (point: GNSSPosition) => {
    setState((s) => {
      return {
        ...s,
        startingPoint: point
      }
    })
  }

  const setTargetPoint = (point: GNSSPosition) => {
    setState((s) => {
      return {
        ...s,
        targetPoint: point
      }
    })
  }

  const sendMessage = (abc: any) => {
    sendJsonMessage(abc)
  }

  const { sendJsonMessage, getWebSocket } = useWebSocket("ws://localhost:8000/ws", {
    onOpen: () => {
      console.log("open")
      setState((s) => {
        return {
          ...s,
          sendJson: sendMessage
        }
      })
    },
    onClose: () => console.log('WebSocket connection closed.'),
    shouldReconnect: (closeEvent) => true,
    onMessage: (event: WebSocketEventMap['message']) =>  {
      const json: Update = JSON.parse(event.data);
      state.sendJson({abc: "aaa"})
      console.log(json)
      if (json.api !== "v2") {
        console.log("received v1 update " + json.type + ". ignoring!");
        return;
      }
      switch (json.type) {
        case "init": {
          const data = json.data as Init;
          setStartPoint(data.start);
          setTargetPoint(data.target);
          break;
        }
        case "position_v2": {
          const data = json.data as StateUpdate;
          updateState(data);
          break;
        }
        case "start_point": {
          const point = json.data as GNSSPosition;
          setStartPoint(point)
          break;
        }
        case "target_point": {
          const point = json.data as GNSSPosition;
          setTargetPoint(point)
          break;
        }
        case "error_message": {
          const error = json.data as BackendError;
          setState((s) => {
            return {
              ...s,
              errors: [...s.errors, error]
            }
          });
          break;
        }
        case "tunnel_heading": {
          const heading = json.data as number;
          setState((s) => {
            return {
              ...s,
              tunnelHeading: heading
            }
          });
        }
      }
    }
  });

  return (
      <>
        <Row>
          <Col>
            <Menu mode="horizontal">
              <Menu.Item onClick={() => navigate("/dashboard")}>
                Dashboard
              </Menu.Item>
              <Menu.Item onClick={() => navigate("/create")}>
                Path Creator
              </Menu.Item>
              <Menu.Item onClick={() => navigate("/settings")}>
                Settings
              </Menu.Item>
              <Menu.Item onClick={() => navigate("/errors")}>
                Errors
              </Menu.Item>
              <Menu.Item onClick={() => navigate("/test")}>
                Test
              </Menu.Item>
            </Menu>
          </Col>
          <Col span={1}>
          </Col>
          <Col style={{display: 'flex', alignItems: 'center'}} flex="auto">
            Deviation Status:&nbsp;<b>{(Math.abs(state.currentLRDeviation)+Math.abs(state.currentDepthDeviation)) < GOOD_DEVIATION_THRESHOLD ? "Good" : "Bad"}</b>
            &nbsp;&nbsp;&nbsp;|&nbsp;&nbsp;&nbsp;
            Tunneled Distance:&nbsp;<b>{Math.round(state.tunneledDistance)}</b>
            &nbsp;&nbsp;&nbsp;|&nbsp;&nbsp;&nbsp;
            Target Distance:&nbsp;<b>{Math.round(state.targetDistance)}</b>
          </Col>
          <Col style={{display: 'flex', alignItems: 'center'}} flex="none">
            {state.lastUpdate}
          </Col>
        </Row>
        <Outlet />
      </>
  )
}

export default App;

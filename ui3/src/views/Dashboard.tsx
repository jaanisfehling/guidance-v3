import React, {useEffect} from "react";
import {useTracked} from "../state";
import {Col, Divider, Row, Statistic} from "antd";
import DepthGraph from "../components/DepthGraph";
import LRGraph from "../components/LRGraph";
import {MapContainer, Polyline, TileLayer, useMap} from 'react-leaflet'
import './Dashboard.css'

const limeOptions = { color: 'lime' }

function MapHandler() {
    const [state,] = useTracked();
    const map = useMap()
    useEffect(() => {
        map.setView([state.startingPoint.lat, state.startingPoint.long])
    }, [state.startingPoint, map])
    return null
}

export function Dashboard() {
    const [state,] = useTracked();

    return (
        <div>
            <Row>
                <Col span={12}>
                    <div>
                        <DepthGraph
                            maxRange={3000}
                            targetCurve={[{x: 4, y: 20}, {x: 1500, y: -500}, {x: 2999, y: 20}]}
                            tunneledCurve={[]}
                        />
                    </div>
                    <div>
                        <LRGraph
                            maxRange={3000}
                            targetCurve={[{x: 1, y: 0}, {x:2999, y: 0}]}
                            tunneledCurve={[]}
                        />
                    </div>
                </Col>
                <Col span={1}>
                    <Divider style={{height: '100%'}} type="vertical" />
                </Col>
                <Col span={11}>
                    <Row gutter={16}>
                        <Col span={6}>
                            <Statistic
                                title={"Tunneled"}
                                value={Math.round(state.tunneledDistance)}
                                suffix={"cm"} groupSeparator={""}
                            />
                        </Col>
                        <Col span={6}>
                            <Statistic
                                title={"Target"}
                                value={Math.round(state.targetDistance)}
                                suffix={"cm"} groupSeparator={""}
                            />
                        </Col>
                        <Col span={6}>
                            <Statistic
                                title={"Depth"}
                                value={Math.round(state.currentDepth)}
                                suffix={"cm"} groupSeparator={""}
                            />
                        </Col>
                        <Col span={6}>
                            <Statistic
                                title={"Speed"}
                                value={Math.round(state.speed)}
                                suffix={"cm"} groupSeparator={""}
                            />
                        </Col>
                    </Row>
                    <Divider />
                    <Row>
                        <Col span={8}>
                            <Statistic
                                title={"Start"}
                                value={`${state.startingPoint.lat.toFixed(3)} | ${state.startingPoint.long.toFixed(3)}`} />
                        </Col>
                        <Col span={8}>
                            <Statistic
                                title={"Target"}
                                value={`${state.targetPoint.lat.toFixed(3)} | ${state.targetPoint.long.toFixed(3)}`} />
                        </Col>
                        <Col span={8}>
                            <Statistic
                                title={"Current"}
                                value={`${state.targetPoint.lat.toFixed(3)} | ${state.targetPoint.long.toFixed(3)}`} />
                        </Col>
                    </Row>
                    <Row style={{height: '400px'}}>
                        <Col span={24}>
                            <div>
                                <MapContainer center={[state.startingPoint.lat, state.startingPoint.long]} zoom={25} scrollWheelZoom={false}>
                                    <MapHandler />
                                    <TileLayer
                                        attribution='&copy; <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors'
                                        url="https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png"
                                    />
                                    <Polyline pathOptions={limeOptions} positions={state.absPath.map(element => [element.lat, element.long])} />
                                </MapContainer>
                            </div>
                        </Col>
                    </Row>
                    <Divider />
                </Col>
            </Row>
        </div>
    )
}
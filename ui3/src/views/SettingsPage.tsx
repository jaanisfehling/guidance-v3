import React from "react";
import {Button, Card, Col, Row, Statistic} from "antd";
import {useTracked} from "../state";

export const SettingsPage = () =>  {
    const [state,] = useTracked();

    return (
        <>
            <Row gutter={16}>
                <Col span={6}>
                    <Card>
                        <Statistic
                            title={"Speed"}
                            value={Math.round(state.speed)}
                            suffix={"cm"} groupSeparator={""}
                        />
                    </Card>
                </Col>
                <Col span={6}>
                    <Card>
                        <Statistic
                            title={"Speed"}
                            value={Math.round(state.speed)}
                            suffix={"cm"} groupSeparator={""}
                        />
                    </Card>
                </Col>
                <Col span={6}>
                    <Card>
                        <Statistic
                            title={"Speed"}
                            value={Math.round(state.speed)}
                            suffix={"cm"} groupSeparator={""}
                        />
                    </Card>
                </Col>
                <Col span={6}>
                    <Card>
                        <Statistic
                            title={"Speed"}
                            value={Math.round(state.speed)}
                            suffix={"cm"} groupSeparator={""}
                        />
                    </Card>
                </Col>
            </Row>
            <Row>
                <Col>
                    <Card title={"Starting Position"}>
                        <Button onClick={() => state.sendJson({type: "command", command: "set_as_starting_point"})}>
                            Use current position
                        </Button>
                    </Card>
                </Col>
            </Row>
        </>
    )
}
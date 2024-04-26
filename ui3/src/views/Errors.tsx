import React from "react";
import {Avatar, Col, List, Row} from "antd";
import {useTracked} from "../state";


export const Errors = () => {
    const [state, updateState] = useTracked();
    return (
        <List
            dataSource={state.errors}
            renderItem={item => (
                <List.Item>
                    <List.Item.Meta
                        avatar={<Avatar src="https://joeschmoe.io/api/v1/random" />}
                        title={item.error_type}
                        description={item.error}
                    />
                </List.Item>
            )}
        />
    )
}
import React, {useState} from 'react';
import { Line } from '@ant-design/plots';
import {Button, Space} from "antd";
import { InputNumber } from 'antd';


function App() {

    const [depthData, setDepthData] = useState([] as Array<any>)
    const [depth, setDepth] = useState(0)
    const [length, setLength] = useState(0)

    const addPoint = () => {
        setDepthData([...depthData, {depth, length: length.toString(), name: "target"}])
    }

    const savePath = () => {
        console.log(depthData)
    }

    const config = {
        data: depthData,
        xField: 'length',
        yField: 'depth',
        label: {},
        tooltip: {
            showMarkers: false,
        },
        state: {
            active: {
                style: {
                    shadowBlur: 4,
                    stroke: '#000',
                    fill: 'red',
                },
            },
        },
        smooth: true,
        interactions: [
            {
                type: 'marker-active',
            },
        ],
    };

    return (
        <div>
            <Space>
                Depth: <InputNumber onChange={value => setDepth(value as any)}/>
                At: <InputNumber onChange={value => setLength(value as any)} />
                <Button type="primary" onClick={addPoint}>Add</Button>
                <Button onClick={() => setDepthData(depthData.slice(0, -1))}>Remove last</Button>
                <Button onClick={() => setDepthData([])}>Reset</Button>
                <Button onClick={() => savePath()}>Save</Button>
            </Space>
            <Line {...config} />
        </div>
    );
}

export default App;

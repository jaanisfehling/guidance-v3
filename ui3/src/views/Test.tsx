import React, { useState, useEffect } from 'react';
import ReactDOM from 'react-dom';
import { Line } from '@ant-design/plots';

export const Test = () => {
    const [data, setData] = useState([] as Array<any>);

    useEffect(() => {
        setData([
            {name: "a", length: '10', depth: 1},
            {name: "a", length: '300', depth: 0},
            {name: "a", length: '600', depth: 1},
            {name: "b", length: '10', depth: 1},
            {name: "b", length: '30', depth: 2},
        ])
    }, []);

    const asyncFetch = () => {
        fetch('https://gw.alipayobjects.com/os/bmw-prod/e00d52f4-2fa6-47ee-a0d7-105dd95bde20.json')
            .then((response) => response.json())
            .then((json) => setData(json))
            .catch((error) => {
                console.log('fetch data failed', error);
            });
    };
    const config = {
        data,
        xField: 'length',
        yField: 'depth',
        seriesField: 'name',
        connectNulls: false,
        legend: {
            position: 'top',
        },
        smooth: true,
        animation: {
            appear: {
                animation: 'path-in',
                duration: 5000,
            },
        },
    };

    // @ts-ignore
    return <Line {...config} />;
};
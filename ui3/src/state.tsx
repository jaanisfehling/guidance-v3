import { useState } from 'react';

import { createContainer } from 'react-tracked';
import GraphPoint from './models/GraphPoint';
import BackendError from "./models/BackendError";
import GNSSPosition from "./models/GNSSPosition";

export const initialState = (sendJson: any) => {
    return {
        depthGraph: [] as any,
        deviationGraph: [] as any,
        targetPath: [] as any,
        sendJson,
        getWebsocket: null as any,
        targetCurve: [] as GraphPoint[],
        tunneledDepthCurve: [] as GraphPoint[],
        tunneledLRCurve: [] as GraphPoint[],
        speed: 0,
        lastUpdate: "" as String,
        targetDistance: -1 as number,
        tunneledDistance: -1 as number,
        currentLRDeviation: 0 as number,
        currentDepthDeviation: 0 as number,
        currentDepth: 0 as number,
        errors: [] as BackendError[],
        startingPoint: {lat: 0, long: 0} as GNSSPosition,
        targetPoint: {lat: 0, long: 0} as GNSSPosition,
        absPath: [] as GNSSPosition[],
        tunnelHeading: 0 as number,
    }
};

const useValue = () => useState(initialState(null));

export const { Provider, useTracked } = createContainer(useValue, { concurrentMode: true });
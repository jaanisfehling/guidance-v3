import {UpdateData} from "./Update";

export default interface StateUpdate extends UpdateData{
    lat: number
    long: number
    alt: number
    progress: number
    dd: number
    hd: number
    depth: number
    timestamp: string
    targetDistance: number
}
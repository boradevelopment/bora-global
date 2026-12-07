// BORA_INCLUDED_IN_SDK
// ^^^ Never remove this! This indicates that this should be included in production builds of libbora
#pragma once

struct IResourceHandle {
    virtual ~IResourceHandle() = default;
    virtual void Release() = 0;
    virtual bool Exists() const = 0;
};

enum ResourceStatus {
    NOTHING = 0,
    CREATED = 1,
    DESTROYED = 2,
    TO_BE_CREATED = 3,
    TO_BE_DESTROYED = 4,
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdelete-incomplete"
template<typename T>
class ResourceHandle : public IResourceHandle {
    T* resource = nullptr;
    T* prevResource = nullptr;
    bool owned;
public:
    ResourceStatus status = ResourceStatus::NOTHING;

    // ~ResourceHandle() override
    // {
    //     ResourceHandle<T>::Release();
    // }

    ResourceHandle() : resource(nullptr), prevResource(nullptr), owned(true) {

    }

    ResourceHandle(T* res, bool owned = true) : owned(owned) {
        Resolve(res);
    }

    void Resolve(T* res, bool owned = true) {
        if (res == nullptr) return;
        this->owned = owned;

        if (resource && this->owned) {
            delete resource;
            resource = nullptr;
        }
        status = CREATED;
        resource = res;
    }

    T* Get() const { return resource; }
    void MoveAsPrevious() {
        if (prevResource)
            delete prevResource; // delete previous one if it existed

        prevResource = resource; // copy pointer
        resource = nullptr;
    };
    T** GetAddress() { return &resource; }
    T** GetPreviousResource() { return &prevResource; };


    void DestroyHandle() {
        delete this;
    }
    bool Exists() const override {
        return status == CREATED;
    }

    bool PlannedToExist() const {
        return status == CREATED || status == TO_BE_CREATED;
    }

    T* operator->() {
        return resource;
    }

    operator T* () const { return resource; }
    operator T** () { return &resource; }
    operator bool() { return Exists(); }

    void Reset() {
        resource = nullptr;
    }

    void Invalidate() {
        if (resource && this->owned) {
            status = DESTROYED;
            delete resource;
        }
        resource = nullptr;
    }


    void Release() override {
        if (resource && this->owned) {
            status = DESTROYED;
            if constexpr (!std::is_same_v<std::remove_cv_t<T>, void*>)
            {
                delete resource;
            }
            resource = nullptr;
        }
    }

};
#pragma clang diagnostic pop